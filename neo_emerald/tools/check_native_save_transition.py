#!/usr/bin/env python3
"""Read-only guard for a completed, uninterrupted Neo Emerald native save.

Checks sector footer structure and byte preservation of the previous newest
slot. It does not validate every payload checksum or prove a saved game is
semantically correct. Never resume a checkpoint captured on a SAVING screen.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

SIZE = 131072
SECTOR = 4096
SLOT = 14 * SECTOR
SIGNATURE = 0x08012025


def inspect(data):
    if len(data) != SIZE:
        raise ValueError('expected 128 KiB native save')
    generations = []
    for slot in range(2):
        headers = [struct.unpack_from('<HHII', data, (slot * 14 + i + 1) * SECTOR - 12)
                   for i in range(14)]
        ids = {row[0] for row in headers}
        counters = {row[3] for row in headers}
        if ids != set(range(14)) or len(counters) != 1 or any(row[2] != SIGNATURE for row in headers):
            raise ValueError(f'slot {slot} has incomplete or inconsistent sector headers')
        generations.append(counters.pop())
    if (generations[0] - generations[1]) % (1 << 32) not in (1, (1 << 32) - 1):
        raise ValueError('save generations are not consecutive')
    newest = 0 if (generations[0] - generations[1]) % (1 << 32) == 1 else 1
    return generations, newest


def verify(before, after, settled):
    old, newest = inspect(before)
    new, current = inspect(after)
    if current == newest or new[current] != (old[newest] + 1) % (1 << 32):
        raise ValueError('expected exactly one completed alternating native save')
    if after[newest * SLOT:(newest + 1) * SLOT] != before[newest * SLOT:(newest + 1) * SLOT]:
        raise ValueError('previous newest slot changed during save')
    if settled != after:
        raise ValueError('battery changed during settling interval')
    return {'before': old, 'after': new, 'preserved_slot': newest,
            'stable_sha256': hashlib.sha256(after).hexdigest()}


def verify_bootstrap(before, after, settled):
    """Explicit first-save mode; never relax established-save validation."""
    if any(len(x) != SIZE for x in (before, after, settled)):
        raise ValueError('expected 128 KiB native save')
    if before != b'\xff' * SIZE:
        raise ValueError('initial battery is not fully erased')
    if after[2 * SLOT:] != before[2 * SLOT:]:
        raise ValueError('auxiliary region changed during first save')
    valid = []
    for slot in range(2):
        block = after[slot * SLOT:(slot + 1) * SLOT]
        if block == b'\xff' * SLOT:
            continue
        rows = [struct.unpack_from('<HHII', block, (i + 1) * SECTOR - 12)
                for i in range(14)]
        if {r[0] for r in rows} != set(range(14)) or any(
                r[2] != SIGNATURE or r[3] != 1 for r in rows):
            raise ValueError('invalid first generation')
        valid.append(slot)
    if len(valid) != 1 or after != settled:
        raise ValueError('expected one stable first generation')
    return {'slot': valid[0], 'stable_sha256': hashlib.sha256(after).hexdigest()}


def bootstrap_self_test():
    blank = b'\xff' * SIZE
    def fixture(slot):
        data = bytearray(blank)
        for i in range(14):
            struct.pack_into('<HHII', data, slot * SLOT + (i + 1) * SECTOR - 12,
                             i, 0, SIGNATURE, 1)
        return bytes(data)
    for slot in range(2):
        good = fixture(slot)
        assert verify_bootstrap(blank, good, good)['slot'] == slot
    good = fixture(1)
    dirty = bytearray(blank)
    dirty[2 * SLOT] = 0
    bad = bytearray(good)
    bad[SLOT + SECTOR - 12] = 99
    duplicate = fixture(0)[:SLOT] + good[SLOT:]
    dirty_after = bytearray(good)
    dirty_after[2 * SLOT] = 0
    for a, b, c in ((blank, dirty_after, dirty_after),
                    (dirty, good, good), (blank, duplicate, duplicate),
                    (blank, bad, bad), (blank, good, blank),
                    (good, good, good), (blank, blank, blank),
                    (blank, good[:-1], good[:-1])):
        try:
            verify_bootstrap(a, b, c)
        except ValueError:
            continue
        raise AssertionError('invalid bootstrap accepted')
    print('PASS: first generation, both slots, eight negative cases')


def self_test():
    def make(a, b):
        data = bytearray(SIZE)
        for s, counter in enumerate((a, b)):
            for i in range(14):
                struct.pack_into('<HHII', data, (s * 14 + i + 1) * SECTOR - 12,
                                 i, 0, SIGNATURE, counter)
        return bytes(data)
    before, after = make(92, 91), make(92, 93)
    assert verify(before, after, after)['preserved_slot'] == 0
    assert verify(make(0xffffffff, 0xfffffffe), make(0xffffffff, 0), make(0xffffffff, 0))['preserved_slot'] == 0
    damaged = bytearray(after)
    struct.pack_into('<HHII', damaged, 11 * SECTOR - 12, 11, 0, SIGNATURE, 93)
    altered = bytearray(after)
    altered[0] = 1
    for candidate, settled in ((damaged, damaged), (altered, altered), (before, before), (after, before)):
        try:
            verify(before, candidate, settled)
        except ValueError:
            continue
        raise AssertionError('invalid save accepted')
    print('PASS: alternating generation, intact backup, stable battery, rollover and negative cases')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bootstrap', action='store_true')
    p.add_argument('--before', type=Path)
    p.add_argument('--after', type=Path)
    p.add_argument('--settled', type=Path)
    args = p.parse_args()
    if not any((args.before, args.after, args.settled)):
        self_test()
        bootstrap_self_test()
        return
    if not all((args.before, args.after, args.settled)):
        p.error('provide all three battery snapshots')
    print(json.dumps((verify_bootstrap if args.bootstrap else verify)(args.before.read_bytes(), args.after.read_bytes(), args.settled.read_bytes()), indent=2))


if __name__ == '__main__':
    main()
