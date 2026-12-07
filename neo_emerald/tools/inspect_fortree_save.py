#!/usr/bin/env python3
"""Read-only Build 27 battery-save evidence; never edits or exports save contents.
Only the first two full SaveBlock1 sectors are checksum-validated. The result
is saved-state evidence, not proof that any flags were earned through gameplay.
"""
import argparse
import json
import struct
from pathlib import Path

SECTOR_SIZE, DATA_SIZE, SIGNATURE = 4096, 3968, 0x08012025
FLAGS_OFFSET, VARS_OFFSET = 0x1270, 0x139C
FLAGS = {
    'fortree_report': 0x1DE, 'lilycove_report': 0x1DF, 'archive_reported': 0x266,
    'b1_scout': 0x273, 'b1_patrol': 0x274, 'b1_tech': 0x275,
    'b1_key': 0x276, 'b1_door': 0x277, 'b1_wave1': 0x278,
    'b1_wave2': 0x279, 'b1_blue': 0x27A, 'b1_green': 0x27B,
    'b2_scout': 0x27C, 'b2_patrol': 0x27D, 'b2_key': 0x27E,
    'b2_wave1': 0x27F, 'b2_wave2': 0x280, 'b2_door': 0x281,
    'b3_guard': 0x282, 'stan_clear': 0x283, 'birch_rescued': 0x284,
    'debrief_done': 0x285, 'entry_guard1': 0x286, 'entry_guard2': 0x287,
}


def checksum(data):
    value = sum(struct.unpack('<992I', data)) & 0xffffffff
    return (value + (value >> 16)) & 0xffff


def inspect(path):
    raw = path.read_bytes()
    if len(raw) != 131072:
        raise ValueError('expected a 128 KiB Build 27 battery save')
    slots = []
    for slot in range(2):
        entries = {}
        counters = set()
        for i in range(slot * 14, (slot + 1) * 14):
            sector = raw[i * SECTOR_SIZE:(i + 1) * SECTOR_SIZE]
            ident, check, sig, counter = struct.unpack_from('<HHII', sector, 0xff4)
            if sig != SIGNATURE or ident >= 14 or ident in entries:
                break
            counters.add(counter)
            entries[ident] = (sector[:DATA_SIZE], check)
        if len(entries) == 14 and len(counters) == 1:
            slots.append((counters.pop(), entries))
    if not slots:
        raise ValueError('no structurally complete save slot')
    counter, entries = max(slots, key=lambda pair: pair[0])
    for ident in (1, 2):
        data, check = entries[ident]
        if checksum(data) != check:
            raise ValueError(f'newest save slot sector {ident} checksum mismatch')
    data = entries[1][0] + entries[2][0]
    x, y, group, number, _ = struct.unpack_from('<hhbbb', data)
    mission, xp = struct.unpack_from('<HH', data, VARS_OFFSET + 2 * 0xfd)
    return {'save_counter': counter, 'map': [group, number], 'position': [x, y],
            'flags': {name: bool(data[FLAGS_OFFSET + flag // 8] & (1 << (flag % 8)))
                      for name, flag in FLAGS.items()},
            'missions': mission, 'xp': xp}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('save', type=Path)
    parser.add_argument('--baseline', type=Path)
    parser.add_argument('--expect-set', choices=FLAGS, action='append', default=[])
    parser.add_argument('--expect-clear', choices=FLAGS, action='append', default=[])
    parser.add_argument('--expect-map', type=int, nargs=2)
    parser.add_argument('--expect-position', type=int, nargs=2)
    parser.add_argument('--expect-only-changed-flags', choices=FLAGS, nargs='*', default=None,
                        help='Exact set of changed tracked flags relative to baseline; empty means none')
    parser.add_argument('--expect-mission-delta', type=int)
    parser.add_argument('--expect-xp-delta', type=int)
    args = parser.parse_args()
    if (args.expect_mission_delta is not None or args.expect_xp_delta is not None
            or args.expect_only_changed_flags is not None) and not args.baseline:
        parser.error('delta expectations require --baseline')
    state = inspect(args.save)
    errors = []
    for name in args.expect_set:
        if not state['flags'][name]:
            errors.append(f'{name} not set')
    for name in args.expect_clear:
        if state['flags'][name]:
            errors.append(f'{name} not clear')
    if args.expect_map is not None and state['map'] != args.expect_map:
        errors.append('map mismatch')
    if args.expect_position is not None and state['position'] != args.expect_position:
        errors.append('position mismatch')
    if args.baseline:
        before = inspect(args.baseline)
        changed = sorted(name for name in FLAGS if before['flags'][name] != state['flags'][name])
        state['changed_tracked_flags'] = changed
        if args.expect_only_changed_flags is not None and set(changed) != set(args.expect_only_changed_flags):
            errors.append(f'tracked flag changes mismatch: expected {sorted(set(args.expect_only_changed_flags))}, got {changed}')
        for name, expected in [('missions', args.expect_mission_delta), ('xp', args.expect_xp_delta)]:
            actual = state[name] - before[name]
            state[name + '_delta'] = actual
            if expected is not None and actual != expected:
                errors.append(f'{name} delta mismatch: expected {expected}, got {actual}')
    state['errors'] = errors
    print(json.dumps(state, indent=2))
    return bool(errors)


if __name__ == '__main__':
    raise SystemExit(main())
