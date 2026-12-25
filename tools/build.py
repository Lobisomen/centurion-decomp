"""Builds the game: CENTURIO.EXE and OVL0.OVL, from src/ alone, and compares them with the original.

    tools/.venv/Scripts/python.exe tools/build.py [--name=NAME]

Each file of src/c and src/asm is compiled or assembled once, and the original linker gets the objects as they are, in
the order of src/centurio.lnk. LZEXE 0.90 packs the program at the end, as it was done in 1990; the linked one stays
next to it as CENTURIO.OLD. The original is only read to compare. The result is in work/build, and in work/build/GAME ready to
play, with the pictures and sounds of the user's own copy.

  library   of Microsoft C 6.0, and the overlay loader of Plink86plus, come from the user's own disks, see unpack.py.
"""
import glob
import os
import re
import shutil
import struct
import subprocess
import sys
import time

import check
import names

ROOT = names.ROOT
FOLDER = os.path.join(ROOT, 'work', check.argument('name', 'build'))
OVERLAY_NAME = 'OVL0'


def run(folder, lines, seconds=30, limit=5e6):
    """Runs lines in DOSBox. The linker sometimes waits for an answer and writes without end, so time and output are limited."""
    conf = os.path.join(folder, 'dosbox.conf')
    with open(conf, 'w', newline='\r\n') as out:
        out.write(check.CONFIG % (check.COMPILERS, folder))
    with open(os.path.join(folder, 'run.bat'), 'w', newline='\r\n') as out:
        out.write('\n'.join(['@echo off'] + lines) + '\n')
    process = subprocess.Popen([check.DOSBOX, '-noconsole', '-conf', conf], cwd=folder,
                               env=dict(os.environ, SDL_VIDEODRIVER='dummy', SDL_AUDIODRIVER='dummy'))
    began = time.time()
    while process.poll() is None:
        if time.time() - began > seconds or any(os.path.getsize(p) > limit for p in glob.glob(folder + '/*')):
            process.kill()
            process.wait()
            return False
        time.sleep(.2)
    return True


def library():
    """Microsoft's setup program made one library out of the parts on the disks. The game was linked with such a one."""
    folder = os.path.join(check.COMPILERS, 'MSC60')
    if not os.path.exists(os.path.join(folder, 'SLIBCE.LIB')):
        run(FOLDER, ['c:\\msc60\\lib c:\\msc60\\slibcr.lib+c:\\msc60\\libh.lib,,c:\\msc60\\slibce.lib; > lib.txt'], 20)
        if not os.path.exists(os.path.join(folder, 'SLIBCE.LIB')):
            raise SystemExit('the library is missing, see unpack.py')


def ready_to_play():
    folder, original = os.path.join(FOLDER, 'GAME'), os.path.join(names.ROOT, 'original')
    os.makedirs(folder, exist_ok=True)
    for name in os.listdir(original):
        new, there = os.path.join(FOLDER, name), os.path.join(folder, name)
        if os.path.exists(new):
            shutil.copyfile(new, there)
        elif not os.path.exists(there):                         # the game may have changed its own files, or saved a game
            shutil.copyfile(os.path.join(original, name), there)
    return folder


def compare():
    """Compares the unpacked program and the overlays with the original, prints what is different, and says whether everything is the same."""
    exe, original = open(os.path.join(FOLDER, 'CENTURIO.EXE'), 'rb').read(), names.program()
    _, last, pages, count, header, _, _, ss, sp, _, ip, cs, table = struct.unpack_from('<13H', exe)
    root = exe[header * 16:pages * 512 - (512 - last if last else 0)]
    relocations = {s * 16 + o for o, s in struct.iter_unpack('<HH', exe[table:table + count * 4])}
    in_root = {r for r in original.relocs if r < len(original.root)}
    files = [open(os.path.join(f, OVERLAY_NAME + '.OVL'), 'rb').read() for f in (FOLDER, os.path.join(names.ROOT, 'original'))]
    # The original program is packed; the packer has filled it up with zeros to a multiple of 32 bytes
    results = [('program, unpacked', root, original.root[:len(root)], not any(original.root[len(root):])),
               ('places to relocate', sorted(relocations), sorted(in_root), True),
               ('start and stack', (cs, ip, ss, sp), tuple(original.entry), True),
               (OVERLAY_NAME + '.OVL', files[0], files[1], True)]
    for what, ours, theirs, rest in results:
        wrong = sum(a != b for a, b in zip(ours, theirs)) + abs(len(ours) - len(theirs))
        print('  %-20s %6d of %6d the same%s' % (what, len(theirs) - wrong, len(theirs), '' if ours == theirs and rest else '   DIFFERENT'))
    return all(ours == theirs and rest for _, ours, theirs, rest in results)


def main():
    script = open(os.path.join(names.SRC, 'centurio.lnk'), encoding='ascii').read()
    in_library = [n.lower() for n in re.findall(r'(?m)^#   (\w+)', script)]
    wanted = [n.lower() for n in re.findall(r'(?m)^FILE (\w+)', script)] + in_library
    jobs = {}
    for path in glob.glob(os.path.join(names.SRC, 'asm', '*.asm')) + glob.glob(os.path.join(names.SRC, 'c', '*.c')):
        name, ending = os.path.splitext(os.path.basename(path))
        if name in jobs:
            raise SystemExit('two files with the name ' + name)
        source = check.Source(path)
        jobs[name] = (source, 'MASM 5.1', '') if ending == '.asm' else (source, check.USUAL, source.options)
    odd = set(jobs) ^ set(wanted)
    print('compiling %d files' % len(wanted), 'not linked: ' + ', '.join(sorted(odd)) if odd else '')
    objects, said = check.compile_all([jobs[n] for n in wanted])
    bad = [n for n in wanted if jobs[n] not in objects]
    if bad:
        raise SystemExit('\n'.join('%s: %s' % (n, said[jobs[n]]) for n in bad))
    os.makedirs(FOLDER, exist_ok=True)
    for name in os.listdir(FOLDER):
        if os.path.isfile(os.path.join(FOLDER, name)):
            os.remove(os.path.join(FOLDER, name))
    for name in wanted:
        with open(os.path.join(FOLDER, name.upper() + '.OBJ'), 'wb') as out:
            out.write(objects[jobs[name]].raw)
    library()
    with open(os.path.join(FOLDER, 'GAME.LNK'), 'w', newline='\r\n') as out:
        out.write(''.join(l + '\n' for l in script.split('\n') if l and l[0] != '#'))
    with open(os.path.join(FOLDER, 'GRAPHICS.TXT'), 'w', newline='\r\n') as out:
        out.write('graphics.lib\ny\n' + ' &\n'.join('+' + n.upper() for n in in_library) + '\nnul\n')
    print('linking')
    ended = run(FOLDER, ['c:\\msc60\\lib @graphics.txt > lib.txt', 'set OBJ=c:\\PLINK224', 'c:\\PLINK224\\plink86 @game.lnk > link.txt'])
    said = open(os.path.join(FOLDER, 'link.txt'), encoding='cp437', errors='replace').read()[-3000:].split('Reserved.')[-1].strip(' \r\n\a')
    print(said)
    if not ended or not os.path.exists(os.path.join(FOLDER, 'CENTURIO.EXE')):
        raise SystemExit('the linker has not made a program')
    same = compare()
    print('packing')
    run(FOLDER, ['c:\\LZEXE090\\lzexe centurio.exe'])
    if not os.path.exists(os.path.join(FOLDER, 'CENTURIO.OLD')):
        raise SystemExit('LZEXE has not packed the program')
    ours, theirs = [open(os.path.join(f, 'CENTURIO.EXE'), 'rb').read() for f in (FOLDER, os.path.join(ROOT, 'original'))]
    wrong = sum(a != b for a, b in zip(ours, theirs)) + abs(len(ours) - len(theirs))
    print('  %-20s %6d of %6d the same%s' % ('CENTURIO.EXE', len(theirs) - wrong, len(theirs), '   DIFFERENT' if wrong else ''))
    same = same and not wrong
    print('ready to play: ' + ready_to_play())
    print('The build is identical to the original.' if same else 'The build is NOT identical to the original.')
    sys.exit(not same)


if __name__ == '__main__':
    main()
