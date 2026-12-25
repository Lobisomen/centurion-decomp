"""Packs like the tool that made the files of the game in 1990: LZSS with a window of 4096 bytes and strings of 3 to 18.

Every group of 8 things starts with a byte that has a bit for each of them, the lowest one first: 1 = plain byte, 0 = a
reference, with 12 bits for the place in the window and 4 for the length. Unpacking leaves the packer much freedom: several
places can have the same string. The choice depends on how it searches. This one keeps the strings of the window in binary
trees, one for each first byte, takes the longest string that it meets on the way down, and of equally long ones the first.
"""
WINDOW, LONGEST, SHORTEST = 4096, 18, 3
START = WINDOW - LONGEST                                        # the window is full of blanks at first, up to here


class Trees:
    """The strings that begin at each place of the window, sorted. A parent of None: not in a tree."""

    def __init__(self):
        self.text = bytearray(b' ' * START + bytes(LONGEST) + bytes(LONGEST - 1))      # its beginning once more at the end
        self.root, self.smaller, self.larger = {}, [None] * WINDOW, [None] * WINDOW
        self.parent = [None] * WINDOW                           # ('root', byte), ('smaller', place) or ('larger', place)
        self.place = self.length = 0

    def put(self, link, node):
        kind, where = link
        getattr(self, kind)[where] = node
        if node is not None:
            self.parent[node] = link

    def set(self, at, byte):
        self.text[at] = byte
        if at < LONGEST - 1:
            self.text[at + WINDOW] = byte

    def add(self, new):
        """Puts the string at `new` into its tree. Finds the longest one that is there already."""
        text = self.text
        key = bytes(text[new:new + LONGEST])
        self.smaller[new] = self.larger[new] = None
        self.length, link, node = 0, ('root', key[0]), self.root.get(key[0])
        while node is not None:
            same = 1
            while same < LONGEST and key[same] == text[node + same]:
                same += 1
            if same > self.length:
                self.place, self.length = node, same
                if same == LONGEST:                             # the new one takes the place of the old one
                    self.put(('smaller', new), self.smaller[node])
                    self.put(('larger', new), self.larger[node])
                    self.put(self.parent[node], new)
                    self.parent[node] = None
                    return
            link = ('larger' if key[same] >= text[node + same] else 'smaller', node)
            node = getattr(self, link[0])[node]
        self.put(link, new)

    def remove(self, old):
        if self.parent[old] is None:
            return
        small, large = self.smaller[old], self.larger[old]
        if small is None or large is None:
            node = large if small is None else small
        else:
            node = small                                        # the largest of the smaller ones
            if self.larger[node] is not None:
                while self.larger[node] is not None:
                    node = self.larger[node]
                self.put(self.parent[node], self.smaller[node])
                self.put(('smaller', node), small)
            self.put(('larger', node), large)
        self.put(self.parent[old], node)
        self.parent[old] = None


def pack(data):
    trees, out, group, flags, count = Trees(), bytearray(), bytearray(), 0, 0
    first, at = 0, START                                        # the oldest place in the window, and the one to pack next
    ahead = min(LONGEST, len(data))
    trees.text[at:at + ahead] = data[:ahead]
    read = ahead
    if not data:
        return b''
    for n in range(1, LONGEST + 1):
        trees.add(at - n)
    trees.add(at)
    while ahead:
        length = min(trees.length, ahead)
        if length < SHORTEST:
            length = 1
            flags |= 1 << count
            group.append(trees.text[at])
        else:
            group += bytes([trees.place & 255, trees.place >> 4 & 0xF0 | length - SHORTEST])
        count += 1
        if count == 8:
            out += bytes([flags]) + group
            group, flags, count = bytearray(), 0, 0
        for _ in range(length):
            trees.remove(first)
            if read < len(data):
                trees.set(first, data[read])
                read += 1
            else:
                ahead -= 1
            first, at = (first + 1) % WINDOW, (at + 1) % WINDOW
            if ahead:
                trees.add(at)
    if count:
        out += bytes([flags]) + group
    return bytes(out)
