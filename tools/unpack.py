"""Finds the old DOS compilers in the user's own folders and copies them into work/compilers.

    python -I tools/unpack.py [FOLDER ...]

Without FOLDER it looks in the folders that settings.ini names as "compilers". It goes through all files there, also inside
of disk images. The names of folders and images do not matter: compilers.txt says which files are needed, and they are known
by their content. The folders stay as they are. Nothing of Microsoft's or Phoenix's is part of this project.
"""
import hashlib
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIG = os.path.join(ROOT, 'config')
TARGET = os.path.join(ROOT, 'work', 'compilers')
LARGEST = 3 << 20                                               # bytes; no disk of that time holds more

# On the disks of C 6.0, packed files have a name that ends in $.
ENDINGS = {'EX$': 'EXE', 'ER$': 'ERR', 'MS$': 'MSG', 'H$': 'H', 'LI$': 'LIB'}


def plain(disk):
    """The sectors of an image. The program HD-COPY packs every track: marker byte, then marker, value, count."""
    if disk[:2] != b'\xff\x18':
        return disk
    size, at, out = disk[15] * 512, 184, bytearray()
    for used in disk[16:16 + (disk[14] + 1) * 2]:
        if not used:
            out += bytes(size)
            continue
        length, = struct.unpack_from('<H', disk, at)
        track, marker, k, before = disk[at + 2:at + 2 + length], disk[at + 2], 1, len(out)
        while k < length:
            packed = track[k] == marker
            out += bytes([track[k + 1]]) * track[k + 2] if packed else track[k:k + 1]
            k += 3 if packed else 1
        assert len(out) - before == size, 'a track has the wrong length'
        at += 2 + length
    return bytes(out)


def files(image):
    """The files of a FAT12 disk image as (name, content)."""
    disk = plain(image)
    sector, cluster, reserved, fats, entries, _, _, fat_size = struct.unpack_from('<HBHBHHBH', disk, 11)
    fat = disk[reserved * sector:]
    root = (reserved + fats * fat_size) * sector
    data = root + entries * 32

    def chain(number):
        out = b''
        while 2 <= number < 0xFF0:
            out += disk[data + (number - 2) * cluster * sector:][:cluster * sector]
            pair, = struct.unpack_from('<H', fat, number * 3 // 2)
            number = pair >> 4 if number & 1 else pair & 0xFFF
        return out

    def folder(raw, before):
        for at in range(0, len(raw) - 31, 32):
            entry = raw[at:at + 32]
            if entry[0] == 0:
                return
            if entry[0] == 0xE5 or entry[11] & 8:
                continue
            name, ending = entry[:8].decode('cp437').strip(), entry[8:11].decode('cp437').strip()
            name += '.' + ending if ending else ''
            first, size = struct.unpack_from('<HI', entry, 26)
            if not entry[11] & 16:
                yield before + name, chain(first)[:size]
            elif name[0] != '.':
                yield from folder(chain(first), before + name + '/')

    return list(folder(disk[root:data], ''))


def expand(packed):
    """Microsoft's packing of 1990: LZSS with a window of 4096 bytes."""
    if packed[:8] != b'SZ \x88\xf0\x27\x33\xd1':
        return packed
    size, = struct.unpack_from('<I', packed, 8)
    window, put, out, at = bytearray(b' ' * 4096), 4096 - 18, bytearray(), 12
    while len(out) < size:
        flags = packed[at]
        at += 1
        for bit in range(8):
            if len(out) >= size:
                break
            if flags >> bit & 1:
                some, at = [packed[at]], at + 1
                window[put] = some[0]
                put = put + 1 & 4095
                out += bytes(some)
            else:
                start = packed[at] | (packed[at + 1] & 0xF0) << 4
                for k in range((packed[at + 1] & 15) + 3):
                    byte = window[start + k & 4095]
                    window[put] = byte
                    put = put + 1 & 4095
                    out.append(byte)
                at += 2
    return bytes(out[:size])


def wanted():
    """[(set, needed, title, {name: SHA-256})] from compilers.txt"""
    sets = []
    for line in open(os.path.join(CONFIG, 'compilers.txt'), encoding='ascii'):
        head = re.match(r'\[(\w+)\] (\w+): (.*)', line)
        if head:
            sets.append((head[1], head[2] == 'needed', head[3], {}))
        elif re.match(r'[0-9a-f]{64} ', line):
            digest, name = line.split()
            sets[-1][3][name] = digest
    return sets


def missing():
    """[(set, needed, title, names)] of the files that are not in work/compilers, or are not the right ones"""
    def right(path, digest):
        return os.path.exists(path) and hashlib.sha256(open(path, 'rb').read()).hexdigest() == digest

    return [(name, needed, title, [n for n, digest in files.items() if not right(os.path.join(TARGET, name, n), digest)])
            for name, needed, title, files in wanted()]


def candidates(folder):
    """(where, name, content) of all small files in a folder and in the disk images there"""
    for path, _, inside in os.walk(folder):
        for name in inside:
            full = os.path.join(path, name)
            if not 0 < os.path.getsize(full) <= LARGEST:
                continue
            with open(full, 'rb') as file:
                content = file.read()
            yield full, name.upper(), content
            if content[:2] == b'\xff\x18' or content[:1] in b'\xeb\xe9':                      # HD-COPY, or a disk's first sector
                try:
                    for one, data in files(content):
                        yield full, one.upper().rpartition('/')[2], data
                except (AssertionError, IndexError, struct.error, UnicodeDecodeError, RecursionError, ZeroDivisionError):
                    pass                                        # it was not an image


def main():
    sys.path[:0] = [os.path.join(ROOT, 'tools')]
    import settings
    folders = sys.argv[1:] or [f.strip() for f in settings.get('compilers').split(';') if f.strip()]
    if not folders:
        raise SystemExit('which folder has the original toolset? Name it here, or as "compilers" in settings.ini')
    places = {}                                                 # {SHA-256: where the file has to be}
    for name, _, _, content in wanted():
        for file, digest in content.items():
            places.setdefault(digest, []).append(os.path.join(TARGET, name, file))
    known = {os.path.basename(p) for paths in places.values() for p in paths}
    found = {}
    for folder in folders:
        if not os.path.isdir(folder):
            raise SystemExit('there is no folder ' + folder)
        for where, name, content in candidates(folder):
            base, _, ending = name.rpartition('.')
            if base + '.' + ENDINGS.get(ending, ending) not in known:
                continue
            try:
                content = expand(content)
            except IndexError:
                continue
            for path in places.get(hashlib.sha256(content).hexdigest(), []):
                if path not in found:
                    os.makedirs(os.path.dirname(path), exist_ok=True)
                    with open(path, 'wb') as out:
                        out.write(content)
                    found[path] = where
    complete = True
    for name, needed, title, absent in missing():
        print('%-9s %-8s %s' % (name, 'complete' if not absent else 'MISSING' if needed else '-', title))
        for where in [] if absent and not needed else sorted({w for p, w in found.items() if os.path.basename(os.path.dirname(p)) == name}):
            print('          from ' + where)
        if absent and needed:
            print('          not found: ' + ', '.join(absent))
            complete = False
    print('everything that is needed is in work/compilers' if complete else 'the identical DOS version cannot be built yet')
    raise SystemExit(0 if complete else 1)


if __name__ == '__main__':
    main()
