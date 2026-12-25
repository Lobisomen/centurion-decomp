"""Read Centurion .DIR/.DAT archives and expand LZSS members, straight from the user's files."""
import struct, os, sys


def read_dir(folder, base):
    d = open(os.path.join(folder, base + '.DIR'), 'rb').read()
    for i in range(0, len(d), 20):
        pos, size = struct.unpack_from('<IH', d, i)
        yield d[i + 6:i + 19].split(b'\0')[0].decode(), pos, size, d[i + 19]


def unlzss(src, want):
    """Okumura-style LZSS: 4096-byte ring preset to spaces, start 0xFEE, 3..18 byte matches."""
    ring, r, out, i, flags = bytearray(b' ' * 4096), 0xFEE, bytearray(), 0, 0
    while i < len(src) and len(out) < want:
        flags >>= 1
        if not flags & 0x100:
            flags = src[i] | 0xFF00; i += 1
        if flags & 1:
            run = (src[i],); i += 1
            for c in run:
                out.append(c); ring[r] = c; r = (r + 1) & 4095
        else:
            pos, n = src[i] | (src[i + 1] & 0xF0) << 4, (src[i + 1] & 15) + 3; i += 2
            for k in range(n):
                c = ring[(pos + k) & 4095]; out.append(c); ring[r] = c; r = (r + 1) & 4095
    return bytes(out), i


def member(folder, base, name):
    dat = open(os.path.join(folder, base + '.DAT'), 'rb').read()
    for n, pos, size, flag in read_dir(folder, base):
        if n == name:
            return dat[pos:pos + size], flag
    raise KeyError(name)


if __name__ == '__main__':
    f = sys.argv[1]; good = bad = 0; other = {}
    for fn in sorted(os.listdir(f)):
        if not fn.endswith('.DIR'): continue
        for n, pos, size, flag in read_dir(f, fn[:-4]):
            raw, _ = member(f, fn[:-4], n)
            if flag == 0x80:
                want = struct.unpack_from('<I', raw)[0]; out, used = unlzss(raw[4:], want)
                ok = len(out) == want and used == len(raw) - 4; good += ok; bad += not ok
                if not ok: print('MISMATCH', fn, n, want, len(out), used, len(raw) - 4)
            else: other.setdefault((flag, raw[:4] if raw[:4] == b'FORM' else '-', n.split('.')[-1]), []).append(raw[:14].hex(' '))
    print('LZSS members ok', good, 'bad', bad); [print(k, len(v), v[:2]) for k, v in other.items()]
