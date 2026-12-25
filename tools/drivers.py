"""Assembles the four sound drivers of src/asm, links and packs each one, and compares it with the one in CENT.DAT.

    tools/.venv/Scripts/python.exe tools/drivers.py

The results are in work/drivers: SPEAKER.LZW and so on are the files as they are in CENT.DAT, with their size in front.
"""
import os
import struct
import sys

import assets
import build
import check
import lzss
import names

FOLDER = os.path.join(names.ROOT, 'work', 'drivers')


def link(objects):
    """{driver: its bytes}, linked with LINK of Microsoft C 6.0. A driver is one segment that begins at 0: the program without its header."""
    os.makedirs(FOLDER, exist_ok=True)
    for name, raw in objects.items():
        with open(os.path.join(FOLDER, name.upper() + '.OBJ'), 'wb') as out:
            out.write(raw)
        if os.path.exists(os.path.join(FOLDER, name.upper() + '.EXE')):
            os.remove(os.path.join(FOLDER, name.upper() + '.EXE'))
    build.run(FOLDER, ['c:\\msc60\\link /NOD %s,%s.EXE,nul,,nul > %s.txt' % (n, n, n) for n in objects])
    out = {}
    for name in objects:
        path = os.path.join(FOLDER, name.upper() + '.EXE')
        if not os.path.exists(path):
            raise SystemExit('the linker has not made ' + name)
        exe = open(path, 'rb').read()
        last, pages, _, header = struct.unpack_from('<4H', exe, 2)
        out[name] = exe[header * 16:pages * 512 - (512 - last if last else 0)]
    return out


def main():
    sources = [check.Source(os.path.join(names.SRC, 'asm', d + '.asm')) for d in names.DRIVERS]
    jobs = [(s, 'MASM 5.1', '') for s in sources]
    objects, said = check.compile_all(jobs)
    if len(objects) < len(jobs):
        raise SystemExit('\n'.join('%s: %s' % (d, said[j]) for d, j in zip(names.DRIVERS, jobs) if j not in objects))
    built, good = link({d: objects[j].raw for d, j in zip(names.DRIVERS, jobs)}), True
    for driver in names.DRIVERS:
        file = driver.upper() + '.LZW'
        packed = struct.pack('<I', len(built[driver])) + lzss.pack(built[driver])
        with open(os.path.join(FOLDER, file), 'wb') as out:
            out.write(packed)
        for what, ours, theirs in ((driver, built[driver], names.image(driver)),
                                   (file, packed, assets.member(os.path.join(names.ROOT, 'original'), 'CENT', file)[0])):
            wrong = sum(a != b for a, b in zip(ours, theirs)) + abs(len(ours) - len(theirs))
            print('  %-20s %6d of %6d the same%s' % (what, len(theirs) - wrong, len(theirs), '' if ours == theirs else '   DIFFERENT'))
            good = good and ours == theirs
    return good


if __name__ == '__main__':
    sys.exit(not main())
