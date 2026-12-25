"""Rebuild Centurion's in-memory program from the user's own game files.

CENTURIO.EXE is packed with LZEXE 0.90 and linked with PLINK86; OVL0.OVL holds
five code overlays plus the initialised data segment. All addresses used here
are linear offsets from the program's load segment (load segment = 0).
"""
import struct, sys, os

DGROUP_SEG = 0x0E66
PLINK_SEG = 0x0A7B
VECTORS, NVECTORS = 0xB09E, 9          # call-through stubs for overlay functions


def unpack_lzexe090(d):
    h = struct.unpack_from('<14H', d)
    if d[:2] != b'MZ' or d[0x1C:0x20] != b'LZ09':
        raise ValueError('not an LZEXE 0.90 file')
    stub = h[4] * 16 + h[11] * 16
    ip, cs, sp, ss, csize, *_ = struct.unpack_from('<8H', d, stub)
    p, out = stub - csize * 16, bytearray()

    def word():
        nonlocal p
        p += 2
        return d[p - 2] | d[p - 1] << 8

    bits, cnt = word(), 16

    def bit():
        nonlocal bits, cnt
        b, bits, cnt = bits & 1, bits >> 1, cnt - 1
        if cnt == 0:
            bits, cnt = word(), 16
        return b

    while True:
        if bit():
            out.append(d[p]); p += 1
            continue
        if not bit():
            n = (bit() << 1 | bit()) + 2
            back = d[p] - 0x100; p += 1
        else:
            lo, hi = d[p], d[p + 1]; p += 2
            back, n = (lo | (hi >> 3) << 8) - 0x2000, (hi & 7) + 2
            if n == 2:
                n = d[p]; p += 1
                if n == 0: break
                if n == 1: continue
                n += 1
        for _ in range(n):
            out.append(out[back])
    r, relocs = stub + 0x19D, []
    for k in range(16):
        c = d[r] | d[r + 1] << 8; r += 2
        for _ in range(c):
            relocs.append(k * 0x10000 + (d[r] | d[r + 1] << 8)); r += 2
    if r != len(d):
        raise ValueError('relocation table does not end at end of file')
    return bytes(out), relocs, (cs, ip, ss, sp)


class Program:
    def __init__(self, folder):
        rd = lambda n: open(os.path.join(folder, n), 'rb').read()
        self.root, self.relocs, self.entry = unpack_lzexe090(rd('CENTURIO.EXE'))
        ovl = rd('OVL0.OVL')
        self.sections = []             # (load_seg, end_seg, bytes)
        # PLINK86 section record: flags, reloc count, load seg, end seg, name, file pos (dword,
        # paragraphs), size (paragraphs). Relocations (4 bytes each) come first, padded to 16.
        for off in [0xB026 + 16 * i for i in range(6)]:
            _fl, nrel, seg, end, _name, pos, _hi, size = struct.unpack_from('<8H', self.root, off)
            data = (pos + (nrel + 3) // 4) * 16
            self.sections.append((seg, end, ovl[data:data + size * 16]))
            for i in range(nrel):
                o, s = struct.unpack_from('<HH', ovl, pos * 16 + 4 * i)
                self.relocs.append(s * 16 + o)
        self.overlays = {i + 1: s for i, s in enumerate(self.sections[:5])}
        self.dgroup = self.sections[5]
        self.vectors = {}              # stub address -> (overlay, target)
        for i in range(NVECTORS):
            a = VECTORS + 12 * i
            op, o, s, n, op2, t, ts = struct.unpack_from('<BHHHBHH', self.root, a)
            assert (op, o, s, op2, ts) == (0x9A, 0x2EC, PLINK_SEG, 0xEA, 0), hex(a)
            self.vectors[a] = (n, t)

    def flat(self, overlay=None):
        """Memory image from load segment 0 with one overlay swapped in."""
        m = bytearray(0x1B270)
        m[:len(self.root)] = self.root
        for s in ([self.overlays[overlay]] if overlay else []) + [self.dgroup]:
            m[s[0] * 16:s[0] * 16 + len(s[2])] = s[2]
        return m


if __name__ == '__main__':
    p = Program(sys.argv[1])
    print('root %d bytes, %d relocs, entry %04x:%04x stack %04x:%04x' % (len(p.root), len(p.relocs), *p.entry))
    for i, (a, b, d) in enumerate(p.sections):
        print('section', i + 1, 'load %05x end %05x file bytes %d' % (a * 16, b * 16, len(d)))
    for a, v in p.vectors.items():
        print('vector %04x -> overlay %d : %04x' % (a, *v))
