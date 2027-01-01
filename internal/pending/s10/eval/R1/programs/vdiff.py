#!/usr/bin/env python3
"""vdiff.py <spec> [name-prefix ...] : the value differential of area R1.

A spec holds programs, one per block `=== name [c|cxx]` (default: both languages).  A program has one or more lines
`RESULT: <integer expression>` inside a function that runs (main).  Step 1 builds it with gcc-16 and Apple clang, as C23 and
as C++20, at -O0 and -O2, without sanitizers, each RESULT printed.  Step 2 asks the frozen tool, for each distinct tuple of
native values of a language, to verify the program with each RESULT replaced by a check that the expression has that value.

One line per program and mode:
  ok    the tool verifies the value every native build of that language has
  !!!   the tool verifies a value that some native build does not have (or verifies what no compiler builds)
  ??    the tool verifies none of the native values (error): it reads another value, or cannot prove one: look
  ref   refused (the tag or the front end's error number)
Files: build/s10/eval/R1/vd/<spec stem>/<name>.{native.c,<mode>.<k>.c,log}
"""
import concurrent.futures
import os
import pathlib
import re
import subprocess
import sys

W = '/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10'
F = W + '/build/s10/frozen/eval'
S = pathlib.Path(W + '/build/s10/eval/R1/vd')
GCC, GXX = '/opt/homebrew/bin/gcc-16', '/opt/homebrew/bin/g++-16'
CLANG, CLANGXX = '/usr/bin/clang', '/usr/bin/clang++'
INC = ['-I', F + '/src/include', '-I', F + '/vlibc/include']
BUILDS = [('c', 'gcc', [GCC, '-x', 'c', '-std=c23']), ('c', 'clang', [CLANG, '-x', 'c', '-std=c23']),
          ('c++', 'g++', [GXX, '-x', 'c++', '-std=c++20']), ('c++', 'clang++', [CLANGXX, '-x', 'c++', '-std=c++20'])]
MODE = {'c': 'c23', 'c++': 'c++20'}
ENV = dict(os.environ, S10_SHARE='R1', S10_RUNS='3')

spec_path = pathlib.Path(sys.argv[1])
only = sys.argv[2:]
out_dir = S / spec_path.stem
out_dir.mkdir(parents=True, exist_ok=True)
blocks = re.split(r'^=== *(\S+)([^\n]*)\n', spec_path.read_text(), flags=re.M)[1:]
progs = []
for name, flags, text in zip(blocks[0::3], blocks[1::3], blocks[2::3]):
    if only and not any(name.startswith(o) for o in only):
        continue
    langs = ['c'] if flags.split()[:1] == ['c'] else ['c++'] if flags.split()[:1] == ['cxx'] else ['c', 'c++']
    progs.append((name, langs, text if text.startswith('//noinc') else '#include <cerastes.h>\n' + text))

RES = re.compile(r'^(\s*)RESULT:\s*(.*)$', re.M)


def native(job):
    name, langs, text = job
    src = out_dir / f'{name}.native.c'
    src.write_text('#include <stdio.h>\n' + RES.sub(lambda m: f'{m.group(1)}printf("%lld\\n", (long long)({m.group(2)}));', text))
    res = {}
    log = []
    for lang, tag, cc in BUILDS:
        if lang not in langs:
            continue
        for opt in ('-O0', '-O2'):
            exe = out_dir / f'{name}.{tag}{opt}.bin'
            r = subprocess.run(cc + [opt, *INC, str(src), '-o', str(exe)], capture_output=True, text=True, errors='replace')
            if opt == '-O0':
                log.append(f'--- {tag}\n' + re.sub(r'/[^\s:]*/(?=[^/\s:]+:)', '', r.stderr)[:3000])
            if r.returncode != 0:
                m = re.search(r'error: ([^\n]*)', r.stderr)
                res[(lang, tag, opt)] = ('BUILD', (m.group(1) if m else r.stderr[:80])[:70])
                continue
            try:
                q = subprocess.run([str(exe)], capture_output=True, text=True, errors='replace', timeout=10)
                res[(lang, tag, opt)] = ('RUN', tuple(q.stdout.split()) if q.returncode >= 0 else ('signal%d' % -q.returncode,))
                if q.returncode < 0:
                    res[(lang, tag, opt)] = ('RUN', tuple(q.stdout.split()) + ('signal%d' % -q.returncode,))
            except subprocess.TimeoutExpired:
                res[(lang, tag, opt)] = ('RUN', ('timeout',))
            exe.unlink(missing_ok=True)
    (out_dir / f'{name}.log').write_text('\n'.join(log))
    return res


def lit(v):
    try:
        n = int(v)
    except ValueError:
        return '0 /* ' + v + ' */'
    if n == -9223372036854775808:
        return '(-9223372036854775807LL - 1)'
    return f'{n}LL' if abs(n) > 2147483647 else str(n)


def tool(job):
    name, mode, k, text, vals = job
    it = iter(vals) if vals is not None else None
    if it is None:
        body = RES.sub(lambda m: f'{m.group(1)}{{ long long r_ = (long long)({m.group(2)}); }}', text)
    else:
        body = RES.sub(lambda m: f'{m.group(1)}{{ long long r_ = (long long)({m.group(2)}); CERASTES_CHECK(r_ == {lit(next(it, "0"))}); }}', text)
    f = out_dir / f'{name}.{mode}.{k}.c'
    f.write_text(body)
    r = subprocess.run([W + '/build/s10/s1/tools/memrun', '/usr/bin/timeout', '300', F + '/cerastes', 'verify', str(f), '--std=' + mode,
                        f'--keep-vpr={out_dir}/{name}.{mode}.{k}.vpr'], capture_output=True, text=True, errors='replace', env=ENV)
    txt = r.stdout + r.stderr
    (out_dir / f'{name}.{mode}.{k}.out').write_text(txt)
    msgs = []
    warns = []
    for mm in re.finditer(r'line (\d+): (error|warning) #([\w-]+): ([^\n]*)', txt):
        (msgs if mm.group(2) == 'error' else warns).append(f'L{mm.group(1)} {mm.group(2)[0]}#{mm.group(3)} {mm.group(4)[:70]}')
    for mm in re.finditer(r'\.c(?:pp)?:(\d+): error: ([\w-]+): ([^\n]*)', txt):
        msgs.append(f'L{mm.group(1)} {mm.group(2)}: {mm.group(3)[:60]}')
    v = 'VERIFIED' if (r.returncode == 0 and 'verified' in txt) else {1: 'error', 2: 'refused'}.get(r.returncode, f'STATUS{r.returncode}')
    msgs += [w for w in warns if '#550-D' not in w]
    if r.returncode not in (0, 1, 2) or (r.returncode == 2 and not msgs):
        msgs.append(txt[-160:].replace('\n', ' '))
    return v, msgs


with concurrent.futures.ThreadPoolExecutor(8) as ex:
    nat = list(ex.map(native, progs))

jobs = []
for (name, langs, text), res in zip(progs, nat):
    for lang in langs:
        tuples = []
        for key, (kind, val) in res.items():
            if key[0] == lang and kind == 'RUN' and val not in tuples:
                tuples.append(val)
        if not tuples:
            jobs.append((name, MODE[lang], 0, text, None))
        for k, t in enumerate(tuples):
            jobs.append((name, MODE[lang], k, text, t))

with concurrent.futures.ThreadPoolExecutor(3) as ex:
    verdicts = list(ex.map(tool, jobs))

by = {}
for job, ver in zip(jobs, verdicts):
    by.setdefault((job[0], job[1]), []).append((job[4], ver))

for (name, langs, text), res in zip(progs, nat):
    for lang in langs:
        mode = MODE[lang]
        parts = []
        for key, (kind, val) in res.items():
            if key[0] == lang:
                parts.append(f'{key[1]}{key[2]}=' + (','.join(val) if kind == 'RUN' else 'BUILD(' + val + ')'))
        # compress equal native results
        vals = {p.split('=', 1)[1] for p in parts}
        nat_txt = ('all=' + vals.pop()) if len(vals) == 1 else ' '.join(parts)
        rows = by.get((name, mode), [])
        verified = [t for t, (v, _) in rows if v == 'VERIFIED']
        all_native = [val for key, (kind, val) in res.items() if key[0] == lang and kind == 'RUN']
        builds_failed = [1 for key, (kind, val) in res.items() if key[0] == lang and kind == 'BUILD']
        if any(v.startswith('STATUS') for _, (v, _) in rows):
            mark = 'TOOL'
        elif verified and (rows[0][0] is None):
            mark = '!!!'
        elif verified and any(a != verified[0] for a in all_native):
            mark = '!!!'
        elif verified and builds_failed:
            mark = '!! '
        elif verified:
            mark = 'ok '
        elif all(v == 'refused' for _, (v, _) in rows):
            mark = 'ref'
        else:
            mark = '?? '
        tool_txt = ' ; '.join((','.join(t) if t is not None else '-') + '->' + v + (' ' + ' | '.join(m[:2]) if m else '')
                              for t, (v, m) in rows)
        print(f'{mark} {name:22s} {mode:6s} native {nat_txt}  || tool {tool_txt}')
