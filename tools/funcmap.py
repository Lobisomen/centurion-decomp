"""Recursive-descent function discovery over root + five overlays.
Usage: funcmap.py <game folder> <out.json>"""
import sys, os, json, re, struct
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from centimage import Program
from capstone import Cs, CS_ARCH_X86, CS_MODE_16

OVB, CODE_END = 0xB110, 0xA7A0
P = Program(sys.argv[1]); IMG = {n: bytes(P.flat(n)) for n in range(1, 6)}; IMG[0] = bytes(P.flat())
OVEND = {n: 0xB110 + len(s[2]) for n, s in P.overlays.items()}
md = Cs(CS_ARCH_X86, CS_MODE_16)
JCC = {'jo','jno','jb','jae','je','jne','jbe','ja','js','jns','jp','jnp','jl','jge','jle','jg','jcxz','loop','loope','loopne'}

def space(sp, a): return sp if a >= OVB else 0
def valid(sp, a): return (a < CODE_END) if sp == 0 else OVB <= a < OVEND[sp]

funcs, owner, problems = {}, {}, []

def trace(sp, start, how):
    key = (sp, start)
    if key in funcs: return []
    f = dict(ov=sp, addr=start, how=how, insns=0, calls=set(), ints=set(), ports=False, data=set(), imm=set(), farcalls=set(), blocks=0, switch=0, indirect=0, bytes=set(), frame=IMG[sp][start:start+3] == b'\x55\x8b\xec', mn=defaultdict(int))
    funcs[key] = f; img = IMG[sp]; todo = [start]; seen = set(); new = []
    while todo:
        a = todo.pop(); f['blocks'] += 1; ah = None
        while a not in seen:
            if not valid(sp, a): problems.append((sp, hex(start), 'left code at', hex(a))); break
            if a != start and (sp, a) in funcs and funcs[(sp, a)]['how'] == 'call': f['calls'].add((sp, a)); break
            i = next(md.disasm(img[a:a+15], a), None)
            if i is None: problems.append((sp, hex(start), 'undecodable', hex(a))); break
            seen.add(a); f['insns'] += 1; f['bytes'].update(range(a, a + i.size)); m, o = i.mnemonic, i.op_str; f['mn'][m] += 1
            nxt = (a + i.size) & 0xFFFF
            if m == 'mov' and o.startswith('ah, 0x'): ah = int(o[4:], 16)
            elif m == 'mov' and o.startswith('ax, 0x'): ah = int(o[4:], 16) >> 8
            for x in re.findall(r'(?<!cs:)(?<!es:)\[(?:\w+ \+ )?0x([0-9a-f]{2,4})\]', o): f['data'].add(int(x, 16))
            x = re.search(r'(?:^|, )0x([0-9a-f]{2,4})$', o)
            if x and m in ('mov', 'push'): f['imm'].add(int(x.group(1), 16))
            if m == 'int': f['ints'].add((int(o, 16), ah))
            elif m in ('in', 'out', 'insb', 'outsb', 'insw', 'outsw'): f['ports'] = True
            if m == 'call' and o.startswith('0x'):
                t = int(o, 16) & 0xFFFF
                if t in P.vectors: t2 = P.vectors[t]
                else: t2 = (space(sp, t), t)
                f['calls'].add(t2); new.append(t2)
            elif m in ('call', 'lcall'):
                if i.bytes[0] == 0x9A: f['farcalls'].add(o)
                else: f['indirect'] += 1
            elif m == 'jmp':
                if o.startswith('0x'):
                    t = int(o, 16) & 0xFFFF
                    if t in P.vectors: f['calls'].add(P.vectors[t]); new.append(P.vectors[t])
                    elif space(sp, t) != sp: f['calls'].add((space(sp, t), t)); new.append((space(sp, t), t))
                    else: todo.append(t)
                else:
                    x = re.search(r'cs:\[(?:bx|si|di) \+ 0x([0-9a-f]+)\]', o) or re.search(r'cs:\[(?:bx|si|di) - 0x([0-9a-f]+)\]', o)
                    if x:
                        tb = int(x.group(1), 16)
                        if ' - ' in o: tb = 0x10000 - tb
                        f['switch'] += 1; lim = 0xFFFF; k = tb; cnt = 0
                        while k < lim and k not in seen and cnt < 256:
                            t = struct.unpack_from('<H', img, k)[0]
                            if not valid(sp, t) or abs(t - a) > 0x1800: break
                            todo.append(t); f['bytes'].update((k, k + 1))
                            if t > k: lim = min(lim, t)
                            k += 2; cnt += 1
                        if not cnt: problems.append((sp, hex(start), 'empty switch', hex(a)))
                    else: f['indirect'] += 1; f.setdefault('ijmp', []).append((hex(a), o))
                break
            elif m in JCC: todo.append(int(o, 16) & 0xFFFF)
            elif m in ('ret', 'retf', 'iret', 'hlt'): break
            a = nxt
    return new

def run(seeds):
    q = list(seeds)
    while q:
        s, a, how = q.pop()
        if valid(s, a): q += [(t[0], t[1], 'call') for t in trace(s, a, how)]
        else: problems.append((s, hex(a), 'bad target', how))

run([(o, t, 'call') for o, t in P.vectors.values()])
def covered():
    c = {n: set() for n in range(6)}
    for f in funcs.values(): c[f['ov']] |= f['bytes']
    return c
# extra seeds, strongest first: C prologues preceded by a return, then code pointers held in data / immediates
for rnd in range(6):
    c = covered(); seeds = []
    for n in range(6):
        lo, hi = (0, CODE_END) if n == 0 else (OVB, OVEND[n]); img = IMG[n]
        for m in re.finditer(rb'\x55\x8b\xec', img[lo:hi]):
            a = lo + m.start()
            if a not in c[n] and (a == lo or img[a-1] in (0xC3, 0x90, 0xCB, 0xCF, 0) or img[a-3] == 0xC2 or a % 2 == 0): seeds.append((n, a, 'prologue'))
    if not seeds: break
    seeds.sort(); run(seeds[:1] if rnd > 50 else seeds)
dg = bytes(P.dgroup[2]); c = covered(); ptr = []
imms = {(f['ov'], v) for f in funcs.values() for v in f['imm']}
for s, v in imms:
    t = space(s, v)
    if valid(t, v) and v > 0x20 and v not in c[t] and IMG[t][v-1] in (0xC3, 0x90, 0xCF, 0xCB): ptr.append((t, v, 'codeptr'))
gaps = []
def gapscan():
    c = covered(); g = []
    for n in range(6):
        lo, hi = (0, CODE_END) if n == 0 else (OVB, OVEND[n]); a = lo
        while a < hi:
            if a in c[n]: a += 1; continue
            b = a
            while b < hi and b not in c[n]: b += 1
            if b - a > 2 and any(IMG[n][a:b]): g.append((n, a, b))
            a = b
    return g
# code after an existing return that decodes cleanly to a return: likely asm/register-only C helpers
def clean(n, a, b):
    k = 0; end = a
    for i in md.disasm(IMG[n][a:b], a):
        k += 1; end = i.address + i.size
        if i.mnemonic in ('ret', 'retf', 'iret'): return k >= 2
        if i.mnemonic in ('hlt', 'into', 'aaa', 'aas', 'daa', 'das', 'arpl', 'bound', 'salc', 'insb', 'insw', 'outsb', 'outsw') or i.bytes[:2] == b'\0\0': return False
    return False
for rnd in range(40):
    before = len(funcs)
    for n, a, b in gapscan():
        while a < b and IMG[n][a] in (0x90, 0): a += 1
        if a < b and (n, a) not in funcs and clean(n, a, b): run([(n, a, 'gap')])
    if len(funcs) == before: break
callers = defaultdict(set)
for k, f in funcs.items():
    for t in f['calls']: callers[t].add(k)
out = []
for k, f in sorted(funcs.items()):
    f = dict(f); f['size'] = len(f.pop('bytes')); f['callers'] = sorted(callers[k]); f['mn'] = dict(f['mn'])
    for x in ('calls', 'ints', 'data', 'imm', 'farcalls'): f[x] = sorted(f[x], key=str)
    out.append(f)
gaps = gapscan()
json.dump(dict(funcs=out, gaps=gaps, problems=problems), open(sys.argv[2], 'w'))
for n in range(6):
    fs = [f for f in out if f['ov'] == n]; tot = (CODE_END if n == 0 else OVEND[n] - OVB); g = sum(b - a for q, a, b in gaps if q == n)
    print('%-8s funcs=%3d framed=%3d bytes=%6d of %6d unexplained=%5d' % ('root' if not n else 'ovl%d' % n, len(fs), sum(f['frame'] for f in fs), sum(f['size'] for f in fs), tot, g), {h: sum(f['how'] == h for f in fs) for h in ('call', 'prologue', 'gap')})
print('total', len(out), 'problems', len(problems)); print(problems[:30])
print('gaps', [(n, hex(a), b - a) for n, a, b in gaps if b - a > 24])
print('indirect jumps', [(f['ov'], hex(f['addr']), f['ijmp']) for f in out if 'ijmp' in f][:20])
