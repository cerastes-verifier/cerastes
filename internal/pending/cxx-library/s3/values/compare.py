#!/usr/bin/env python3
"""compare.py <rows.txt> <outdir>: every reader's value of every row, per library; then the front end's verdict."""
import subprocess, sys, re, os, collections, json
from concurrent.futures import ThreadPoolExecutor
rows_file, out = (sys.argv + ["rows.txt", "cmp"])[1:3]
S3 = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s3'
FE = f'{S3}/frozen/base/cerastes-fe'
W = S3[:-len('/build/cxx-library/s3')]
EDG_BASE = re.search(r'^export EDG_BASE="(.*)"$', open(f'{W}/build/env.sh').read(), re.M).group(1)
FE_ENV = dict(os.environ, EDG_BASE=EDG_BASE)
CER = f'{S3}/frozen/base/cerastes'
G15 = '--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15'
READERS = {
    's16': [('gxx16', ['g++-16']), ('clang-s16', ['clang++-21'])],
    's15': [('gxx15', ['g++-15']), ('clang-s15', ['clang++-21', G15])],
    'libcxx': [('clang-libcxx', ['clang++-21', '-stdlib=libc++'])],
}
STDLIB = {'s16': 'libstdc++', 's15': 'libstdc++-15', 'libcxx': 'libc++'}
CONDS = {'libstdc++': {'s16', 's15'}, 'libc++': {'libcxx'}, 'libstdc++>=16': {'s16'}, 'libstdc++<16': {'s15'}}
KINDS = {'include', 'decl', 'sizeof', 'alignof', 'value', 'same', 'signed'}

def parse(path):
    res = []
    for n, l in enumerate(open(path).read().splitlines(), 1):
        if not l or l.startswith('#'):
            continue
        first, rest = l.split(' ', 1)
        libs = {'s16', 's15', 'libcxx'}
        if first not in KINDS:
            libs = set().union(*(CONDS[c] for c in first.split(',')))
            first, rest = rest.split(' ', 1)
        res.append((n, libs, first, rest))
    return res

def prefix(rows, lib):
    p = ''.join(f'#include {t}\n' for _, libs, k, t in rows if k == 'include' and lib in libs)
    p += '#include <cstdio>\n#include <type_traits>\n'
    p += ''.join(t + '\n' for _, libs, k, t in rows if k == 'decl' and lib in libs)
    return p

def ab(t):
    a, b = t.rsplit(' , ', 1)
    return a, b

def stmt(n, kind, t):
    if kind in ('sizeof', 'alignof'):
        return f'static void r{n}() {{ std::printf("{n} %lld\\n", (long long){kind}({t})); }}'
    if kind == 'value':
        return f'static void r{n}() {{ constexpr long long c = (long long)({t}); std::printf("{n} %lld\\n", c); }}'
    if kind == 'same':
        a, b = ab(t)
        return f'static void r{n}() {{ std::printf("{n} %d\\n", (int)std::is_same_v<{a}, {b}>); }}'
    return f'static void r{n}() {{ std::printf("{n} %d\\n", (int)std::is_signed_v<{t}>); }}'

def native(rows, lib, name, cmd, opt):
    """the reader's printed values; rows whose line does not compile are listed, then left out"""
    pre = prefix(rows, lib)
    todo = [(n, k, t) for n, libs, k, t in rows if k not in ('include', 'decl') and lib in libs]
    path = f'{out}/{name}{opt}.cpp'
    dropped = {}
    head = pre.count('\n')
    for it in range(40):
        live = [r for r in todo if r[0] not in dropped]
        with open(path, 'w') as f:
            f.write(pre)
            f.write(''.join(stmt(*r) + '\n' for r in live))
            f.write('int main() {\n' + ''.join(f'r{r[0]}();\n' for r in live) + '}\n')
        extra = ['-std=c++20', opt, '-w', '-o', f'{out}/{name}{opt}.bin', path, '-latomic']
        if cmd[0].startswith('clang'):
            extra += ['-ferror-limit=0', '-ftemplate-backtrace-limit=0', '-fno-caret-diagnostics']
        else:
            extra += ['-fmax-errors=0', '-ftemplate-backtrace-limit=0', '-fno-diagnostics-show-caret', '-fno-diagnostics-color']
        p = subprocess.run(['nice', '-n', '10'] + cmd + extra, capture_output=True, text=True, errors='replace')
        if p.returncode == 0:
            break
        found = False
        for m in re.finditer(re.escape(path) + r':(\d+):\d+: (?:fatal )?(error|note|required)?(.*)', p.stderr):
            i = int(m.group(1)) - head - 1
            if 0 <= i < len(live):
                if live[i][0] not in dropped:
                    dropped[live[i][0]] = m.group(0).split(': ', 1)[1][:200]
                    found = True
        if not found:
            raise SystemExit(f'{name}{opt}: {p.stderr[:3000]}')
    else:
        raise SystemExit(f'{name}{opt}: no fixpoint')
    o = subprocess.run([f'{out}/{name}{opt}.bin'], capture_output=True, text=True, check=True).stdout
    return {int(a): int(b) for a, b in (l.split() for l in o.splitlines())}, dropped

def fe_words(stdlib):
    p = subprocess.run([CER, '--cerastes_print_edg_command', 'c++20', f'--stdlib={stdlib}'], capture_output=True, text=True, check=True)
    return [w for w in p.stdout.split('\n')[:-1] if not w.startswith('-D__CERASTES__')]

def assertion(n, kind, t, v):
    if kind in ('sizeof', 'alignof'):
        return f'static_assert({kind}({t}) == {v}, "R{n}");'
    if kind == 'value':
        return f'static_assert((long long)({t}) == {"(-9223372036854775807LL - 1)" if v == -2**63 else str(v) + "LL"}, "R{n}");'
    if kind == 'same':
        a, b = ab(t)
        return f'static_assert(std::is_same_v<{a}, {b}> == {v}, "R{n}");'
    return f'static_assert(std::is_signed_v<{t}> == {v}, "R{n}");'

def front_chunk(rows, lib, values, tag, chunk, k):
    pre = prefix(rows, lib)
    head = pre.count('\n')
    name = f'fe-{lib}-{tag}-{k}.cpp'
    with open(f'{out}/{name}', 'w') as f:
        f.write(pre)
        f.write(''.join(assertion(n, kd, t, values[n]) + '\n' for n, kd, t in chunk))
    p = subprocess.run(['nice', '-n', '10', FE] + fe_words(STDLIB[lib]) + ['--no_code_gen', '--error_limit=100000', name],
                       capture_output=True, text=True, errors='replace', env=FE_ENV, cwd=out)
    log = p.stdout + p.stderr
    open(f'{out}/{name}.log', 'w').write(f'rc {p.returncode}\n' + log)
    bad, other = {}, []
    for l in log.splitlines():
        m = re.match(r'"([^"]+)", line (\d+): (catastrophic error|error|internal error)(.*)', l)
        if m:
            i = int(m.group(2)) - head - 1
            if m.group(1) == name and 0 <= i < len(chunk):
                bad.setdefault(chunk[i][0], m.group(3) + m.group(4))
            else:
                other.append(l[:300])
        elif re.match(r'(cerastes(-fe)?: |.*(catastrophic|internal) error)', l) and 'back end did not run' not in l:
            other.append(l[:300])
    if 'Error limit' in log or 'catastrophic' in log or p.returncode not in (0, 2):
        raise SystemExit(f'{name}: rc {p.returncode}: {log[-2000:]}')
    print(f'{name}: done, failing {len(bad)}', flush=True)
    return bad, other

def front(rows, lib, values, tag, pool):
    """the front end in the cerastes configuration with the words `cerastes verify` gives it (vlibc's directories too)"""
    todo = [(n, k, t) for n, libs, k, t in rows if k not in ('include', 'decl') and lib in libs and n in values]
    futs = [pool.submit(front_chunk, rows, lib, values, tag, todo[i:i + 3000], str(i // 3000)) for i in range(0, len(todo), 3000)]
    return futs, len(todo)

def main():
    os.makedirs(out, exist_ok=True)
    rows = parse(rows_file)
    out_abs = os.path.abspath(out)
    text = {n: (k, t) for n, _, k, t in rows}
    jobs = [(lib, name, cmd, opt) for lib, rs in READERS.items() for name, cmd in rs for opt in ('-O0', '-O2')]
    with ThreadPoolExecutor(5) as ex:
        res = dict(zip([(j[0], j[1] + j[3]) for j in jobs], ex.map(lambda j: native(rows, *j), jobs)))
    report = []
    pool = ThreadPoolExecutor(8)
    pend = {lib: front(rows, lib, res[(lib, READERS[lib][0][0] + '-O0')][0], READERS[lib][0][0] + '-O0', pool) for lib in READERS}
    fes = {}
    for lib, (futs, count) in pend.items():
        bad, other = {}, []
        for f in futs:
            b, o = f.result()
            bad.update(b)
            other += o
        fes[lib] = (len(futs), bad, other, count)
    for lib, rs in READERS.items():
        names = [name + opt for name, _ in rs for opt in ('-O0', '-O2')]
        allrows = [n for n, libs, k, _ in rows if k not in ('include', 'decl') and lib in libs]
        differ, drop = [], collections.defaultdict(dict)
        for n in allrows:
            vals = {r: res[(lib, r)][0].get(n) for r in names}
            for r in names:
                if n in res[(lib, r)][1]:
                    drop[n][r] = res[(lib, r)][1][n]
            if len(set(vals.values())) > 1:
                differ.append((n, vals))
        report.append(f'== {lib}: {len(allrows)} rows, readers {names}')
        report.append(f'rows on which the compilers differ or one does not compile: {len(differ)}')
        for n, vals in differ:
            report.append(f'  C {n} {" ".join(text[n])} :: {vals} {drop.get(n, "")}')
        report.append(f'rows no reader compiles: {sum(1 for n in allrows if len(drop.get(n, {})) == len(names))}')
        for n in allrows:
            if len(drop.get(n, {})) == len(names):
                report.append(f'  N {n} {" ".join(text[n])} :: {next(iter(drop[n].values()))}')
        ref = names[0]
        rc, bad, other, count = fes[lib]
        report.append(f'front end ({STDLIB[lib]}) against {ref}: {rc} runs, asserted {count}, failing rows {len(bad)}, other error lines {len(other)}')
        for n, msg in sorted(bad.items()):
            report.append(f'  F {n} {" ".join(text[n])} :: {ref}={res[(lib, ref)][0][n]} {msg[:200]}')
        report += [f'  O {c}x {o}' for o, c in collections.Counter(other).most_common(30)]
        print(f'{lib}: front end done, failing {len(bad)}', flush=True)
    json.dump({f'{k[0]}/{k[1]}': v[0] for k, v in res.items()}, open(f'{out}/values.json', 'w'))
    open(f'{out}/report.txt', 'w').write('\n'.join(report) + '\n')

if __name__ == "__main__":
    main()
