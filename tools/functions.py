"""The list of all functions of the original: where they are, how long, and who calls them.

It is made by funcmap.py from the game's own files, the first time that something needs it, and kept in work/funcs.json.
"""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FILE = os.path.join(ROOT, 'work', 'funcs.json')


def load():
    if not os.path.exists(FILE):
        os.makedirs(os.path.dirname(FILE), exist_ok=True)
        new = '%s.%d' % (FILE, os.getpid())                     # several programs may do this at the same time
        subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'funcmap.py'), os.path.join(ROOT, 'original'), new],
                       check=True, stdout=subprocess.DEVNULL)
        os.replace(new, FILE)
    with open(FILE, encoding='utf-8') as file:
        return json.load(file)['funcs']
