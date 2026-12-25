"""Says what is there, what is missing, and whether the game can be built.

    tools/.venv/Scripts/python.exe tools/ready.py

Nothing is changed. The files of the game are compared with config/game_files.txt, the original toolset with config/compilers.txt.
"""
import hashlib
import importlib.metadata
import os
import sys

import settings
import unpack

ROOT = settings.ROOT
PACKAGES = {'capstone': '5.0.9'}


def tell(good, what, help_=''):
    print('%-8s %s' % ('ok' if good else 'MISSING', what))
    if not good:
        for line in help_.split('\n'):
            print('         ' + line)
    return good


def packages():
    good = True
    for name, tested in PACKAGES.items():
        try:
            there = importlib.metadata.version(name)
        except importlib.metadata.PackageNotFoundError:
            there = None
        good &= tell(there is not None, 'Python package %s %s%s' % (name, there or tested, '' if there in (None, tested) else ' (tested with %s)' % tested),
                     'python -m pip install -r requirements.txt')
    return good


def game_files():
    folder, absent, other = os.path.join(ROOT, 'original'), [], []
    lines = [line.split() for line in open(os.path.join(ROOT, 'config', 'game_files.txt'), encoding='ascii') if line[0] != '#']
    for digest, name in lines:
        path = os.path.join(folder, name)
        if not os.path.exists(path):
            absent.append(name)
        elif hashlib.sha256(open(path, 'rb').read()).hexdigest() != digest:
            other.append(name)
    good = tell(not absent, 'files of the game in the folder original (%d of %d)' % (len(lines) - len(absent), len(lines)),
                'Copy all files of both disks there.' + (' Not found: ' + ', '.join(absent) if len(absent) < len(lines) else ''))
    if good:
        good = tell(not other, 'version 1.00B of 29 May 1990',
                    'These files are not the known ones: %s\nThe disks may have files with the same name: try the one of the other disk.' % ', '.join(other))
    return good


def dosbox():
    program = os.path.normpath(os.path.join(settings.get('dosbox'), 'DOSBox.exe'))
    return tell(os.path.exists(program), 'DOSBox: ' + program, 'Install DOSBox 0.74-3, or write its folder into settings.ini: dosbox = ...')


def compilers():
    good = True
    for _, needed, title, absent in unpack.missing():
        if needed:
            good &= tell(not absent, title, 'Run tools/unpack.py, see README.md. Not found: ' + ', '.join(absent))
    return good


def main():
    good = [packages(), game_files(), dosbox(), compilers()]
    print()
    print('ready, run tools/build.py' if all(good) else 'not ready yet')
    raise SystemExit(0 if all(good) else 1)


if __name__ == '__main__':
    main()
