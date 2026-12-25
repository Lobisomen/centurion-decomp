"""Compiles files of src/ and compares each object as it is, all code, data and empty variables, with the original.

    tools/.venv/Scripts/python.exe tools/whole.py [FILE ...] [--show]

Nothing is cut out, nothing is tried a second time and nothing comes from the original. config/files.txt says where each
file begins: its code, its data and its empty variables. It is a test on the way. Only a clean build of everything, linked
by the linker and identical to the original, counts as done.
"""
import os
import re
import struct
import sys

import check
import names

ROOT, NEW = names.ROOT, names.SRC


def files():
    """[(name, overlay, code, data, bss)]; - for a file without data or empty variables"""
    out = []
    for line in open(os.path.join(ROOT, 'config', 'files.txt'), encoding='ascii'):
        w = line.split('#')[0].split()
        if w:
            out.append((w[0], int(w[1][0]), int(w[1][2:], 16), *(None if x == '-' else int(x, 16) for x in w[2:4])))
    return out


def fixups(raw):
    """{segment: [(offset, kind, relative, target, extra)]} of all segments"""
    out, at, names_, segs, groups, ext, threads, last = {}, 0, [''], [None], [None], [None], {}, None
    index = lambda r, p: (r[p], p + 1) if r[p] < 128 else ((r[p] & 127) << 8 | r[p + 1], p + 2)
    while at < len(raw):
        kind, size = raw[at], struct.unpack_from('<H', raw, at + 1)[0]
        r, at, p = raw[at + 3:at + 2 + size], at + 3 + size, 0
        if kind == 0x96:
            while p < len(r):
                names_.append(r[p + 1:p + 1 + r[p]].decode('cp437'))
                p += 1 + r[p]
        elif kind == 0x98:
            segs.append(names_[index(r, (1 if r[0] >> 5 else 4) + 2)[0]])
        elif kind == 0x9A:
            groups.append(names_[index(r, 0)[0]])
        elif kind in (0x8C, 0xB4, 0xB0, 0xB8):
            while p < len(r):
                ext.append(r[p + 1:p + 1 + r[p]].decode('cp437'))
                _, p = index(r, p + 1 + r[p])
                if kind in (0xB0, 0xB8):
                    many, p = r[p] == 0x61, p + 1
                    for _ in range(2 if many else 1):
                        p += {0x81: 3, 0x84: 4, 0x88: 5}.get(r[p], 1)
        elif kind == 0xA0:
            segment, p = index(r, 0)
            last = segment, struct.unpack_from('<H', r, p)[0]
        elif kind == 0x9C:
            while p < len(r):
                first = r[p]
                p += 1
                if not first & 0x80:
                    method, value = first >> 2 & 7, None
                    if first & 0x40 == 0 or method < 3:
                        value, p = index(r, p)
                    threads[first >> 6 & 1, first & 3] = method & 3, value
                    continue
                offset, what = (first & 3) << 8 | r[p], r[p + 1]
                p += 2
                if not what & 0x80 and what >> 4 & 7 < 3:
                    _, p = index(r, p)
                if what & 8:
                    method, value = threads[0, what & 3]
                else:
                    method, (value, p) = what & 3, index(r, p)
                extra = 0
                if not what & 4:
                    extra, p = struct.unpack_from('<H', r, p)[0], p + 2
                out.setdefault(segs[last[0]], []).append((last[1] + offset, first >> 2 & 15, not first & 0x40, [segs, groups, ext][method][value], extra))
    return out


def commons(raw):
    out, at = [], 0
    while at < len(raw):
        kind, size = raw[at], struct.unpack_from('<H', raw, at + 1)[0]
        r, at, p = raw[at + 3:at + 2 + size], at + 3 + size, 0
        while kind == 0xB0 and p < len(r):
            name = r[p + 1:p + 1 + r[p]].decode('cp437')
            p += 3 + r[p]
            n = {0x81: 3, 0x84: 4}.get(r[p], 1)
            out.append((name, int.from_bytes(r[p + 1:p + n], 'little') if n > 1 else r[p]))
            p += n
    return out


def located(obj, place, overlay, publics):
    """{segment: (our bytes at the place of the original, the original's bytes, places without a name)}"""
    table = {**names.addresses(overlay), **publics}
    image, out, all_fixups = names.image(overlay), {}, fixups(obj.raw)
    at_data = names.DATA_SEGMENT * 16
    for segment, start, base in (('_TEXT', place[0], 0), ('_DATA', place[1], at_data), ('CONST', None, at_data)):
        mine, unknown = bytearray(obj.content.get(segment, b'')), []
        if not mine:
            continue
        if start is None:
            out[segment] = bytes(mine), b'', ['no place for it in files.txt']
            continue
        for offset, kind, relative, target, extra in all_fixups.get(segment, []):
            if kind == 2:
                mine[offset:offset + 2] = struct.pack('<H', names.DATA_SEGMENT)
                continue
            value = int.from_bytes(mine[offset:offset + 2], 'little') + extra
            known = {'_TEXT': place[0], '_DATA': place[1], '_BSS': place[2], 'DGROUP': 0}.get(target, table.get(target.upper()))
            if known is None:
                unknown.append(target)
                known = 0
            value += known - (start + offset + 2 if relative else 0)
            mine[offset:offset + 2] = struct.pack('<H', value & 0xFFFF)
        out[segment] = bytes(mine), bytes(image[base + start:base + start + len(mine)]), unknown
    return out


def main():
    wanted, listed = [a for a in sys.argv[1:] if a[0] != '-'], files()
    jobs = {}
    for name, *place in listed:
        path = os.path.join(NEW, 'c', name + '.c')
        if os.path.exists(path) and (not wanted or name in wanted):
            source = check.Source(path)
            jobs[name] = (source, check.USUAL, source.options), place
    objects, said = check.compile_all([j for j, _ in jobs.values()])
    good, everywhere = 0, {}
    for name, (job, (overlay, code, data, bss)) in jobs.items():
        if job in objects:
            starts = {'_DATA': data, '_BSS': bss}
            everywhere.update((n.upper(), starts[s] + o) for n, (s, o) in objects[job].publics.items() if starts.get(s) is not None)
    everywhere = {n: a for n, a in everywhere.items() if n not in names.addresses()}
    for name, (job, (overlay, code, data, bss)) in jobs.items():
        if job not in objects or said[job]:
            print('%-9s %s' % (name, said[job] or 'no object'))
        if job not in objects:
            continue
        obj = objects[job]
        starts = {'_TEXT': code, '_DATA': data, '_BSS': bss}
        publics = {n.upper(): starts[s] + o for n, (s, o) in obj.publics.items() if starts.get(s) is not None}
        known, wrong = names.addresses(overlay), []
        for n, a in publics.items():
            if known.get(n, a) != a:
                wrong.append('%s is at %04x, not %04x' % (n, a, known[n]))
        for segment, (mine, theirs, unknown) in located(obj, (code, data, bss), overlay, {**everywhere, **publics}).items():
            n = sum(a != b for a, b in zip(mine, theirs)) + abs(len(mine) - len(theirs))
            if n or unknown:
                first = next((k for k, (a, b) in enumerate(zip(mine, theirs)) if a != b), min(len(mine), len(theirs)))
                wrong.append('%s: %d of %d bytes differ, first at %04x %s' % (segment, n, len(mine), (starts.get(segment) or 0) + first, ' '.join(unknown[:5])))
                if '--data' in sys.argv and segment != '_TEXT':
                    for k in range(first & ~15, min(len(mine), (first & ~15) + 64), 16):
                        print('   %04x %-48s %-48s %s' % (starts[segment] + k, theirs[k:k + 16].hex(' '), mine[k:k + 16].hex(' '), ''.join(chr(b) if 32 <= b < 127 else '.' for b in theirs[k:k + 16])))
                if '--show' in sys.argv and segment == '_TEXT':
                    check.show(theirs, mine, code)
        sizes = 'code %04x-%04x' % (code, code + len(obj.code))
        for s, a in (('_DATA', data), ('_BSS', bss)):
            if obj.content.get(s):
                sizes += '  %s %04x-%04x' % (s[1:].lower(), a or 0, (a or 0) + len(obj.content[s]))
        good += not wrong
        print('%-9s %s  %s' % (name, 'the same as a whole' if not wrong else 'DIFFERS', sizes), *wrong[:12], sep='\n    ' if wrong else '  ')
    print('%d of %d files are the same as a whole; %d are listed' % (good, len(jobs), len(listed)))


if __name__ == '__main__':
    main()
