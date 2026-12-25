"""Names and addresses in the original.

The lists are in config/: functions.csv has the functions of the game, variables.txt the variables. symbols.txt adds the C
library and names that only the assembly code uses; it wins where the two disagree.

The four sound drivers are programs of their own. Wherever a number of an overlay is expected, "speaker", "adlib", "roland"
or "tandy" stands for one of them; their names are in drivers.txt.
"""
import csv
import os
import re

import functions as original_functions
from assets import member, unlzss
from centimage import Program

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC, CONFIG = os.path.join(ROOT, 'src'), os.path.join(ROOT, 'config')
DATA_SEGMENT = 0x0E66
DRIVERS = ('speaker', 'adlib', 'roland', 'tandy')
_images = {}
_program = Program(os.path.join(ROOT, 'original'))


def image(overlay=0):
    """The memory of the original with one overlay loaded."""
    if overlay not in _images and overlay in DRIVERS:
        packed = member(os.path.join(ROOT, 'original'), 'CENT', overlay.upper() + '.LZW')[0]
        _images[overlay] = bytes(unlzss(packed[4:], int.from_bytes(packed[:4], 'little'))[0])
    if overlay not in _images:
        _images[overlay] = bytes(_program.flat(overlay) if overlay else _program.flat())
    return _images[overlay]


def program():
    """The original, as tools/centimage.py reads it"""
    return _program


def code_names():
    """The names of all functions, those of the library too, in capitals"""
    return {name.upper() for name, _ in functions().values()} | {name.upper() for name, (kind, *_) in _symbols().items() if kind == 'code'}


def driver(name):
    """{address: (name, size)} of the functions and of the variables of a sound driver"""
    lines = [line.split('#')[0].split() for line in open(os.path.join(CONFIG, 'drivers.txt'), encoding='utf-8')]
    mine = sorted((int(w[1], 16), w[2], int(w[3]) if len(w) > 3 else 0) for w in lines if w and w[0] == name)
    starts = [a for a, _, size in mine if not size] + [len(image(name))]
    code = {a: (n, starts[starts.index(a) + 1] - a) for a, n, size in mine if not size}
    tables = [(a, n, size) for a, n, size in mine if size]
    ends = [a for a, _, _ in tables[1:]] + [starts[0]]           # everything up to the next name belongs to a variable
    return code, {a: (n, max(size, end - a)) for (a, n, size), end in zip(tables, ends)}


def functions():
    """{(overlay, address): (name, size)}; pieces of a function that were counted alone are left out."""
    out, seen = {}, set()
    sizes = {(f['ov'], f['addr']): f['size'] for f in original_functions.load()}
    for row in _table():
        overlay, address = row['id'].split(':')
        if overlay.isdigit() and re.fullmatch(r'\w{1,31}', row['name'] or '') and row['name'] not in seen:
            seen.add(row['name'])
            key = int(overlay), int(address, 16)
            out[key] = row['name'], sizes[key]
    for name, (kind, overlay, address, size) in _symbols().items():
        if kind == 'code':
            out[overlay, address] = name, size or sizes.get((overlay, address), 0)
    return out


def listed():
    """All (overlay, address) of functions.csv, without the sound drivers"""
    ids = [row['id'].split(':') for row in _table()]
    return [(int(overlay), int(address, 16)) for overlay, address in ids if overlay.isdigit()]


def _table():
    with open(os.path.join(CONFIG, 'functions.csv'), encoding='utf-8') as file:
        return list(csv.DictReader(file))


def stubs():
    """{address: (overlay, address)}: the ways into the overlays"""
    return _program.vectors


def variables():
    """{address in the data segment: (name, size)}"""
    lines = [line.split() for line in open(os.path.join(CONFIG, 'variables.txt'), encoding='utf-8') if line[0] != '#']
    out = {int(address, 16): (name, int(size)) for address, size, name in lines}
    for name, (kind, _, address, size) in _symbols().items():
        if kind == 'data':
            out[address] = name, size or 2
    return out


def _symbols():
    """symbols.txt: NAME data ADDRESS SIZE, or NAME code OVERLAY:ADDRESS [SIZE]"""
    out = {}
    for line in open(os.path.join(CONFIG, 'symbols.txt'), encoding='utf-8'):
        words = line.split('#')[0].split()
        if words:
            name, kind, where = words[:3]
            overlay, _, address = where.rpartition(':')
            out[name] = kind, int(overlay or 0), int(address, 16), int(words[3]) if len(words) > 3 else 0
    return out


def addresses(overlay=0):
    """{NAME as the compiler writes it: address}"""
    if overlay in DRIVERS:
        return {name.upper(): address for table in driver(overlay) for address, (name, _) in table.items()}
    out = {name.upper(): address for address, (name, _) in variables().items()}
    out.update((name.upper(), address) for name, (kind, _, address, _) in _symbols().items() if kind == 'data')
    known = functions()
    out.update((name.upper(), address) for name, (kind, where, address, _) in _symbols().items() if kind == 'code' and where in (0, overlay))
    out.update((known[target][0].upper(), stub) for stub, target in _program.vectors.items() if target in known)
    out.update((name.upper(), address) for (where, address), (name, _) in known.items() if where in (0, overlay))
    return out
