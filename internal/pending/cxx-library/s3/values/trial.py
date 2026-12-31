#!/usr/bin/env python3
"""Which lines of a list compile: trial(lines, flags, tag) -> the set of indexes that compile with no diagnostic
pointing at them; repeated until the chosen lines compile together."""
import re, subprocess, os
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
LIB = {
    'clang-s16': (['clang++-21', '-std=c++20'], 'all-s16.cpp'),
    'clang-s15': (['clang++-21', '-std=c++20', '--gcc-install-dir=/usr/lib/gcc/x86_64-linux-gnu/15'], 'all-s16.cpp'),
    'clang-libcxx': (['clang++-21', '-std=c++20', '-stdlib=libc++'], 'all-libcxx.cpp'),
    'gxx-16': (['g++-16', '-std=c++20'], 'all-s16.cpp'),
    'gxx-15': (['g++-15', '-std=c++20'], 'all-s16.cpp'),
}

def chunk_run(reader, tag, idx, lines, keep):
    cmd, allf = LIB[reader]
    pre = open(os.path.join(HERE, allf)).read() + '#include <type_traits>\n'
    head = pre.count('\n')
    path = os.path.join(HERE, 'trial', f'{tag}-{reader}-{idx[0]}.cpp')
    good = list(idx)
    for it in range(40):
        with open(path, 'w') as f:
            f.write(pre)
            for i in good:
                f.write(lines[i] + '\n')
        extra = ['-fsyntax-only', '-w']
        if reader.startswith('clang'):
            extra += ['-ferror-limit=0', '-ftemplate-backtrace-limit=0', '-fconstexpr-backtrace-limit=1', '-fno-caret-diagnostics']
        else:
            extra += ['-fmax-errors=0', '-ftemplate-backtrace-limit=0', '-fno-diagnostics-show-caret', '-fno-diagnostics-color']
        r = subprocess.run(['nice', '-n', '10'] + cmd + extra + [path], capture_output=True, text=True, errors='replace')
        if r.returncode == 0:
            return good
        bad = set()
        for m in re.finditer(re.escape(path) + r':(\d+):', r.stderr):
            n = int(m.group(1)) - head - 1
            if 0 <= n < len(good):
                bad.add(good[n])
        if not bad:
            # no line named: bisect
            if len(good) == len(idx) and len(idx) == 1:
                print('no line named', path, r.stderr[:300], flush=True)
            if len(good) == 1:
                return []
            mid = len(good) // 2
            return (chunk_run(reader, tag, good[:mid], lines, keep) if good[:mid] else []) + \
                   (chunk_run(reader, tag, good[mid:], lines, keep) if good[mid:] else [])
        good = [i for i in good if i not in bad]
        if not good:
            return []
    raise SystemExit(f'no fixpoint {path}')

def trial(lines, reader, tag, size=400, workers=8):
    chunks = [list(range(i, min(i + size, len(lines)))) for i in range(0, len(lines), size)]
    with ThreadPoolExecutor(workers) as ex:
        res = list(ex.map(lambda c: chunk_run(reader, tag, c, lines, None), chunks))
    return {i for r in res for i in r}

def line_of(form, expr, n):
    if form in ('value', 'mvalue', 'tmplv'):
        return f'constexpr long long v_{n} = (long long)({expr});'
    return f'static_assert(sizeof({expr}) > 0);'
