#!/usr/bin/env python3
# usage: runprobes.py <probes dir> <cerastes binary> <include dir> <out.txt>
# One line per program: what `cerastes verify` says (no Silicon: the silicon_timeout hook; "accepted" = Viper written), the value that the
# program's function returns in that Viper, and, for programs with a MAIN block, what the clang 21 and gcc builds print.
import concurrent.futures as cf, os, re, subprocess, sys, tempfile
P, B, I, O = sys.argv[1:5]
files = sorted(os.path.join(r, f) for r, _, fs in os.walk(P) for f in fs if f.endswith(('.c', '.cpp')))
def native(c, f, td):
    x = os.path.join(td, 'x_' + c[0].replace('+', 'p'))
    p = subprocess.run(c + ['-w', '-DMAIN', '-I' + I, '-o', x, f], capture_output=True, text=True)
    if p.returncode: 
        m = re.search(r'error: (.*)', p.stderr); return 'does not build: ' + (m.group(1)[:70] if m else '?')
    return subprocess.run([x], capture_output=True, text=True, timeout=20).stdout.strip()
def one(f):
    cpp = f.endswith('.cpp')
    with tempfile.TemporaryDirectory() as td:
        v = os.path.join(td, 'o.vpr')
        try:
            p = subprocess.run([B, 'verify', os.path.basename(f), '--std=' + ('c++20' if cpp else 'c23'), '--keep-vpr=' + v, '--cerastes_verify_selftest=silicon_timeout'], cwd=os.path.dirname(f), capture_output=True, text=True, timeout=200)
        except subprocess.TimeoutExpired:
            return f'{os.path.relpath(f, P)} | TIMEOUT'
        out = p.stdout + p.stderr
        errs = re.findall(r'line (\d+): error #?([\w-]+)', out)
        if os.path.exists(v):
            res = re.findall(r'res := ([^;\n]+)', open(v).read())
            s = 'accepted; res := ' + (', '.join(res) if res else '-')
        else:
            s = 'refused: ' + ', '.join(f'L{l} {e}' for l, e in errs[:3]) if errs else 'exit %d: %s' % (p.returncode, out.strip()[:120])
        n = ''
        if 'MAIN' in open(f).read():
            cs = [['clang++-21', '-std=c++20'], ['g++', '-std=c++20']] if cpp else [['clang-21', '-std=c23'], ['gcc', '-std=c23']]
            n = ' | clang %s | gcc %s' % tuple(native(c, f, td) for c in cs)
        return f'{os.path.relpath(f, P)} | {s}{n}'
with cf.ThreadPoolExecutor(8) as ex: lines = list(ex.map(one, files))
open(O, 'w').write('\n'.join(lines) + '\n'); print(len(lines), 'programs;', sum('| refused' in l for l in lines), 'refused;', sum('| accepted' in l for l in lines), 'accepted')
