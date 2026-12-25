"""Runs the original toolset and compares what it makes with the original. Used by build.py, drivers.py and whole.py.

An assembly file says which part of the original it is: "; original: 0:0000-01b5". In a C file every function has a comment
in front with its address: "/* 0:7302 - ... */".

The compilers run in DOSBox, without a window. They come out of the user's own disk images, see unpack.py.
"""
import concurrent.futures
import glob
import os
import re
import shutil
import subprocess
import sys
import tempfile

import names
import settings
from omf import Object

ROOT = names.ROOT
DOSBOX = os.path.join(settings.get('dosbox'), 'DOSBox.exe')
COMPILERS = os.path.join(ROOT, 'work', 'compilers')
FOLDERS = {'5.1': 'msc51', '6.0': 'msc60', '6.0a': 'msc60a', 'MASM 5.1': 'masm51'}
USUAL = '6.0'
OPTIONS = '/Os /Oelg'                                # small code; variables in registers, loops, repeated expressions
ALWAYS = '/c /W0 /Gs /Gc'                                           # no stack checks, Pascal calling order
WORKERS = 8                                                     # every one is a DOSBox, and so a processor core

CONFIG = """[sdl]
output=surface
[dosbox]
memsize=16
[cpu]
core=dynamic
cycles=max
[mixer]
nosound=true
[autoexec]
@echo off
mount c "%s"
mount d "%s"
d:
call run.bat
exit
"""


def argument(name, default=''):
    return next((a[len(name) + 3:] for a in sys.argv if a.startswith('--%s=' % name)), default)


class Source:
    """A file of asm/ or c/."""

    def __init__(self, path):
        self.path = path
        self.name, self.ending = os.path.splitext(os.path.basename(path))
        assert len(self.name) <= 8, 'DOS cannot use this name: ' + path
        self.text = open(path, encoding='ascii').read()
        self.key = os.path.abspath(path).replace(ROOT, '').replace('\\', '/').lstrip('/')
        self.functions = {}                                     # {name: (overlay, address)}
        if self.ending == '.asm':
            m = re.search(r'(?m)^; original: (\w+):(\w+)-(\w+)', self.text)
            self.overlay, self.start, self.end = int(m[1]) if m[1].isdigit() else m[1], int(m[2], 16), int(m[3], 16)
            for f in re.finditer(r'(?m)^(\w+)\s+proc\b', self.text):
                self.functions[f[1]] = None
        else:
            for f in re.finditer(r'/\* (\d):([0-9a-f]{4})\b[^/]*?\*/\s*\n([^\n;{]*?)(\w+)\(', self.text):
                self.functions[f[4]] = int(f[1]), int(f[2], 16)
            option = re.search(r'/\* options: (.*?) \*/', self.text)
            self.options = option[1] if option else OPTIONS


def run_dos(folder, lines):
    path = os.path.join(folder, 'dosbox.conf')
    with open(path, 'w', newline='\r\n') as out:
        out.write(CONFIG % (COMPILERS, folder))
    with open(os.path.join(folder, 'run.bat'), 'w', newline='\r\n') as out:
        out.write('\n'.join(['@echo off'] + lines) + '\n')
    subprocess.run([DOSBOX, '-noconsole', '-conf', path], cwd=folder, timeout=100, check=False,
                   env=dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy'))


def compile_all(jobs):
    """jobs: [(source, version, options)]. Returns {job: object} and {job: what the compiler said}."""
    results, said = {}, {}
    top = tempfile.mkdtemp(prefix='centurion_')

    def part(k):
        mine = jobs[k::WORKERS]
        if not mine:
            return
        folder = os.path.join(top, 'p%d' % k)
        os.mkdir(folder)
        lines, before = ['set TMP=d:\\'], None
        for n, (source, version, options) in enumerate(mine):
            with open(os.path.join(folder, source.name + source.ending), 'w', encoding='ascii', newline='\r\n') as out:
                out.write(source.text)
            for header in glob.glob(os.path.join(os.path.dirname(source.path), '*.[hi]*')):
                with open(os.path.join(folder, os.path.basename(header)), 'w', encoding='ascii', newline='\r\n') as out:
                    out.write(open(header, encoding='ascii').read())
            if source.ending == '.asm':
                lines.append('c:\\%s\\masm %s,%d.obj,nul,nul; > %d.txt' % (FOLDERS[version], source.name, n, n))
                continue
            if version != before:
                lines += ['set PATH=c:\\' + FOLDERS[version], 'set INCLUDE=c:\\%s\\include' % FOLDERS[version]]
                before = version
            lines.append('cl %s %s /Fo%d.obj %s.c > %d.txt' % (ALWAYS, options, n, source.name, n))
        run_dos(folder, lines)
        for n, job in enumerate(mine):
            path, text = (os.path.join(folder, '%d.%s' % (n, e)) for e in ('obj', 'txt'))
            message = open(text, encoding='cp437').read() if os.path.exists(text) else 'nothing came back'
            bad = re.findall(r'(?m)^.*(?:error|warning).*$', message, re.I)
            said[job] = '\n'.join(b for b in bad if not re.search(r'0 (Warning|Severe) ', b)) or ('' if os.path.exists(path) else message)
            if os.path.exists(path):
                results[job] = Object(path)

    try:
        with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
            list(pool.map(part, range(WORKERS)))
    finally:
        shutil.rmtree(top, ignore_errors=True)
    return results, said


def place(obj, start, end, address, table, original):
    """The machine code from start to end as it would be at an address of the original, and what is not known."""
    code, unknown, fixed = bytearray(obj.code[start:end]), [], set()
    by_offset = {o: n for n, (s, o) in obj.publics.items() if s == '_TEXT'}
    for offset, kind, relative, target, extra in obj.fixups:
        at = offset - start
        if not 0 <= at < len(code):
            continue
        fixed.add(at)
        if kind == 2:                                           # a segment
            code[at:at + 2] = (names.DATA_SEGMENT if target in ('DGROUP', '_DATA') else 0).to_bytes(2, 'little')
            continue
        value = int.from_bytes(code[at:at + 2], 'little') + extra
        if target.upper() in table:
            value += table[target.upper()]
        elif target == '_TEXT':
            inside = start <= value <= end
            value = value - start + address if inside else table.get(by_offset.get(value, ''), 0)
        elif target in obj.content and original:
            # A text of this file: right if the original has the same text at the place that it uses
            text = obj.content[target][value:].split(b'\0')[0] + b'\0'
            there = int.from_bytes(original[at:at + 2], 'little')
            if names.image()[names.DATA_SEGMENT * 16 + there:][:len(text)] == text:
                value = there
            else:
                memory = names.image()[names.DATA_SEGMENT * 16 + there:]
                unknown.append('%a (original: %04x %a)' % (text[:-1].decode('cp437'), there, memory[:80].split(b'\0')[0].decode('cp437')))
        else:
            unknown.append(target)
        if relative:
            value -= address + at + 2
        code[at:at + 2] = (value & 0xFFFF).to_bytes(2, 'little')
    # Calls within the file: the compiler has put in the distance, but in the original it is another one
    for one in disassemble(bytes(code), address):
        at = one.address - address
        if one.bytes[0] == 0xE8 and at + 1 not in fixed:
            to = (one.operands[0].imm - address + start) & 0xFFFF
            if not start <= to < end and by_offset.get(to) in table:
                code[at + 1:at + 3] = (table[by_offset[to]] - one.address - 3 & 0xFFFF).to_bytes(2, 'little')
    return bytes(code), unknown


def disassemble(code, address):
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    md.detail = True
    return md.disasm(code, address)


def show(original, code, address, all_lines=False):
    import difflib

    def lines(code):
        for i in disassemble(code, address):
            text = ('%s %s' % (i.mnemonic, i.op_str)).replace(' ptr', '')
            jump = i.mnemonic[0] == 'j' or i.mnemonic in ('call', 'loop')
            yield i.address, i.mnemonic if jump and i.size < 4 else text + i.bytes.hex(), '%-20s %s' % (i.bytes.hex(' '), text)

    a, b = list(lines(original)), list(lines(code))
    match = difflib.SequenceMatcher(None, [x[1] for x in a], [y[1] for y in b], False)
    for tag, i1, i2, j1, j2 in match.get_opcodes():
        if tag == 'equal' and not all_lines:
            if i2 - i1 > 4:
                print('    %04x  ... %d the same' % (a[i1][0], i2 - i1))
                continue
        for n in range(max(i2 - i1, j2 - j1)):
            x = '%04x %-56s' % (a[i1 + n][0], a[i1 + n][2]) if i1 + n < i2 else ' ' * 61
            y = '%04x %s' % (b[j1 + n][0], b[j1 + n][2]) if j1 + n < j2 else ''
            print('  %s %s | %s' % (' ' if tag == 'equal' else '*', x, y))


def likeness(original, code, address):
    """From 0 to 1: how much of the code does the same, whatever register or place on the stack it uses for it."""
    import difflib

    def lines(code):
        for i in disassemble(code, address):
            text = i.mnemonic + ' ' + i.op_str
            if re.fullmatch(r'(push|pop) (si|di)|sub sp, .*|mov sp, bp|nop ', text):
                continue
            jump = i.mnemonic[0] == 'j' or i.mnemonic == 'loop'
            yield i.mnemonic if jump else re.sub(r'\br\b( [+] r\b)?', 'r', re.sub(r'\b[abcd][xhl]\b|\b[sd]i\b', 'r', re.sub(r'\[bp [+-] \w+\]', 'local', text)))

    a, b = list(lines(original)), list(lines(code))
    return difflib.SequenceMatcher(None, a, b, False).ratio()


def check(source, obj, tables):
    """[(function, overlay, address, original, ours, unknown)] for every function of a file; the whole file for assembly."""
    if source.ending == '.asm':
        table = tables(source.overlay)
        original = names.image(source.overlay)[source.start:source.end]
        code, unknown = place(obj, 0, len(obj.code), source.start, table, original)
        return [('', source.overlay, source.start, original, code, unknown)]
    out = []
    starts = sorted(o for s, o in obj.publics.values() if s == '_TEXT') + [len(obj.code)]
    known = names.functions()
    for name, (overlay, address) in source.functions.items():
        start = (obj.publics.get(name.upper()) or obj.publics['_' + name])[1]
        end = starts[starts.index(start) + 1]
        original = names.image(overlay)[address:address + known[overlay, address][1]]
        code, unknown = place(obj, start, end, address, tables(overlay), original)
        if len(code) == len(original) + 1 and code[-1] == 0x90:
            code = code[:-1]                                    # filling up to an even address
        out.append((name, overlay, address, original, code, unknown))
    return out
