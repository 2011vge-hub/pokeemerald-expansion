#!/usr/bin/env python3
"""Read-only structural QA for Neo Emerald's two 14-sector save slots.

This checks footer IDs, signatures, and generation counters, not payload
checksums, SaveBlock semantics, or the game's exact slot selection logic.
No private save is required by the synthetic self-test used in CI.
"""
import argparse
from collections import Counter
import json
from pathlib import Path
import struct

SECTOR_SIZE = 4096
SLOT_SECTORS = 14
SAVE_SIZE = 32 * SECTOR_SIZE
FOOTER = struct.Struct('<HHII')
SIGNATURE = 0x08012025


def inspect(data):
    if len(data) != SAVE_SIZE:
        raise ValueError(f'Expected {SAVE_SIZE} bytes, got {len(data)}')
    slots = []
    for slot in range(2):
        rows = []
        for i in range(slot * SLOT_SECTORS, (slot + 1) * SLOT_SECTORS):
            sector_id, _, signature, counter = FOOTER.unpack_from(
                data, (i + 1) * SECTOR_SIZE - FOOTER.size)
            rows.append((sector_id, signature, counter))
        ids = Counter(r[0] for r in rows)
        missing = sorted(set(range(SLOT_SECTORS)) - ids.keys())
        duplicates = sorted(k for k, count in ids.items() if count > 1)
        out_of_range = sorted(k for k in ids if k >= SLOT_SECTORS)
        bad_signatures = sum(r[1] != SIGNATURE for r in rows)
        counters = sorted(set(r[2] for r in rows))
        complete = not (missing or duplicates or out_of_range or
                        bad_signatures or len(counters) != 1)
        slots.append(dict(slot=slot, complete=complete, missing=missing,
                          duplicates=duplicates, out_of_range=out_of_range,
                          bad_signatures=bad_signatures, counters=counters))
    return slots


def self_test():
    data = bytearray(SAVE_SIZE)
    for slot in range(2):
        for i in range(SLOT_SECTORS):
            physical = slot * SLOT_SECTORS + i
            FOOTER.pack_into(data, (physical + 1) * SECTOR_SIZE - FOOTER.size,
                             (i + 3) % SLOT_SECTORS, 0, SIGNATURE, 104 + slot)
    assert all(s['complete'] for s in inspect(data))
    # Session 25 failure shape: overwrite logical sector 4 with sector 5.
    FOOTER.pack_into(data, 2 * SECTOR_SIZE - FOOTER.size, 5, 0, SIGNATURE, 105)
    bad, good = inspect(data)
    assert not bad['complete'] and bad['missing'] == [4]
    assert bad['duplicates'] == [5] and bad['counters'] == [104, 105]
    assert good['complete']
    FOOTER.pack_into(data, 2 * SECTOR_SIZE - FOOTER.size, 4, 0, 0, 104)
    assert inspect(data)[0]['bad_signatures'] == 1
    FOOTER.pack_into(data, 2 * SECTOR_SIZE - FOOTER.size, 99, 0, SIGNATURE, 104)
    assert inspect(data)[0]['out_of_range'] == [99]
    assert not any(s['complete'] for s in inspect(bytes(SAVE_SIZE)))
    try:
        inspect(data[:-1])
    except ValueError:
        pass
    else:
        raise AssertionError('truncated save accepted')
    print('PASS: synthetic save-slot header checks')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--save', type=Path, help='Private native battery save; never modified')
    args = parser.parse_args()
    if args.save is None:
        self_test()
        return 0
    slots = inspect(args.save.read_bytes())
    print(json.dumps({'scope': 'footer structure only', 'slots': slots}, indent=2))
    return 0 if all(s['complete'] for s in slots) else 1


if __name__ == '__main__':
    raise SystemExit(main())
