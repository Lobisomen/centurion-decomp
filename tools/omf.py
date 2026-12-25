"""Reads what the original compilers and MASM write: object files (OMF)."""
import struct


def _index(record, at):
    if record[at] < 128:
        return record[at], at + 1
    return (record[at] & 127) << 8 | record[at + 1], at + 2


class Object:
    """raw (the file itself), code, publics {name: (segment, offset)} and fixups [(offset, kind, relative, target, extra)] of the code segment,
    and the content of all segments."""

    def __init__(self, path):
        raw, at = open(path, 'rb').read(), 0
        self.raw = raw
        names, self.segments, groups, externals = [''], [None], [None], [None]
        self.publics, self.fixups, threads = {}, [], {}
        content, last = {}, None
        while at < len(raw):
            kind, size = raw[at], struct.unpack_from('<H', raw, at + 1)[0]
            r, at = raw[at + 3:at + 2 + size], at + 3 + size
            p = 0
            if kind == 0x96:                                    # names
                while p < len(r):
                    names.append(r[p + 1:p + 1 + r[p]].decode('cp437'))
                    p += 1 + r[p]
            elif kind == 0x98:                                  # segment
                p = 1 if r[0] >> 5 else 4
                length, = struct.unpack_from('<H', r, p)
                name, p = _index(r, p + 2)
                self.segments.append(names[name])
                content[len(self.segments) - 1] = bytearray(length)
            elif kind == 0x9A:                                  # group
                name, p = _index(r, 0)
                groups.append(names[name])
            elif kind == 0x8C or kind == 0xB4:                  # names from elsewhere
                while p < len(r):
                    externals.append(r[p + 1:p + 1 + r[p]].decode('cp437'))
                    _, p = _index(r, p + 1 + r[p])
            elif kind == 0xB0 or kind == 0xB8:                  # variables without a value
                while p < len(r):
                    externals.append(r[p + 1:p + 1 + r[p]].decode('cp437'))
                    _, p = _index(r, p + 1 + r[p])
                    many = r[p] == 0x61
                    p += 1
                    for _ in range(2 if many else 1):
                        p += {0x81: 3, 0x84: 4, 0x88: 5}.get(r[p], 1)
            elif kind == 0x90:                                  # names for elsewhere
                _, p = _index(r, 0)
                segment, p = _index(r, p)
                p += 0 if segment else 2
                while p < len(r):
                    name = r[p + 1:p + 1 + r[p]].decode('cp437')
                    p += 1 + r[p]
                    offset, = struct.unpack_from('<H', r, p)
                    _, p = _index(r, p + 2)
                    self.publics[name] = self.segments[segment], offset
            elif kind == 0xA0:                                  # content
                segment, p = _index(r, 0)
                offset, = struct.unpack_from('<H', r, p)
                content[segment][offset:offset + len(r) - p - 2] = r[p + 2:]
                last = segment, offset
            elif kind == 0x9C:                                  # places the linker fills in
                while p < len(r):
                    first = r[p]
                    p += 1
                    if not first & 0x80:                        # a target used several times
                        method = first >> 2 & 7
                        value = None
                        if first & 0x40 == 0 or method < 3:
                            value, p = _index(r, p)
                        threads[first >> 6 & 1, first & 3] = method & 3, value
                        continue
                    offset = (first & 3) << 8 | r[p]
                    what = r[p + 1]
                    p += 2
                    if not what & 0x80 and what >> 4 & 7 < 3:
                        _, p = _index(r, p)
                    if what & 8:
                        method, value = threads[0, what & 3]
                    else:
                        method = what & 3
                        value, p = _index(r, p)
                    extra = 0
                    if not what & 4:
                        extra, = struct.unpack_from('<H', r, p)
                        p += 2
                    target = [self.segments, groups, externals][method][value]
                    if self.segments[last[0]] == '_TEXT':
                        self.fixups.append((last[1] + offset, first >> 2 & 15, not first & 0x40,
                                            target, extra))
        self.content = {self.segments[n]: bytes(content[n]) for n in content}
        self.code = self.content.get('_TEXT', b'')
