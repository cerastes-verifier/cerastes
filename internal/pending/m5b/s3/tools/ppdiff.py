#!/usr/bin/env python3
"""usage: ppdiff.py <cpfe> <edg tree>: `#if (a op b)` over edge values of intmax_t / uintmax_t, shift counts 0..65, every
other arithmetic operator, in C23 and C++20; a line draws pp_value_wraps exactly when the mathematical result differs
(Python integers).  Prints the differences."""
import re, subprocess, sys, os, tempfile
cpfe, tree = sys.argv[1:3]
MIN, MAX, UMAX = -(1 << 63), (1 << 63) - 1, (1 << 64) - 1
SIGNED = [0, 1, 2, 3, 5, 7, -1, -2, -3, -5, MIN, MIN + 1, MAX, MAX - 1, 1 << 62, (1 << 62) - 1, (1 << 62) + 1, 1 << 61,
          3 << 61, 1 << 15, 1 << 16, 1 << 31, 1 << 32, 1 << 47, 1 << 48, 0x5555555555555555, 0x2000000000000001,
          -(1 << 62), -(1 << 32), 0xFFFF, 0x7FFF000000000000, 3037000499, 3037000500]
UNSIGNED = [0, 1, 2, 3, 5, 1 << 62, (1 << 63) - 1, 1 << 63, (1 << 63) + 1, UMAX, UMAX - 1, 0x5555555555555555,
            0xFFFF, 1 << 32, 1 << 48]
def lit(v, u):
    if u:
        return f'{v}u'
    if v == MIN:
        return f'(-{MAX} - 1)'
    return str(v) if v >= 0 else f'(-{-v})'
cases = []
def add(text, wraps):
    cases.append((text, wraps))
for a, au in [(v, False) for v in SIGNED] + [(v, True) for v in UNSIGNED]:
    for b in range(0, 66):
        for bu in (False,) + ((True,) if b in (0, 1, 62, 63, 64) else ()):
            if b >= 64:
                wl = wr = True
            else:
                wl = (a << b) > UMAX if au else (a < 0 or (a << b) > MAX)
                wr = False
            add(f'{lit(a, au)} << {lit(b, bu)}', wl)
            add(f'{lit(a, au)} >> {lit(b, bu)}', wr)
    # a shift of a shifted value: past the sign bit and back into range
    for b, c in ((62, 2), (63, 1), (32, 32), (61, 3), (1, 62), (31, 32), (2, 62)):
        first = a << b
        w1 = first > UMAX if au else (a < 0 or first > MAX)
        if not w1:
            w2 = (first << c) > UMAX if au else (first << c) > MAX
            add(f'({lit(a, au)} << {b}) << {c}', w2)
        else:
            add(f'({lit(a, au)} << {b}) << {c}', True)
ALL = [(v, False) for v in SIGNED] + [(v, True) for v in UNSIGNED]
for a, au in ALL:
    add(f'-{lit(a, au)}', (a != 0) if au else (a == MIN))
    for b, bu in ALL:
        u = au or bu
        conv = u and ((not au and a < 0) or (not bu and b < 0))
        x, y = (a & UMAX, b & UMAX) if u else (a, b)
        lo, hi = (0, UMAX) if u else (MIN, MAX)
        for op in '+-*/%':
            if op in '/%' and b == 0:
                continue
            if op == '+':
                r = x + y
            elif op == '-':
                r = x - y
            elif op == '*':
                r = x * y
            else:
                q = abs(x) // abs(y) * (1 if (x >= 0) == (y >= 0) else -1)
                r = q
            add(f'{lit(a, au)} {op} {lit(b, bu)}', conv or not lo <= r <= hi)
total = bad = 0
env = dict(os.environ, EDG_BASE=tree + '/bases/docker/dev-env/gcc')
for std, ext in (('--c23', 'c'), ('--c++20', 'cpp')):
    with tempfile.TemporaryDirectory() as d:
        src = f'{d}/t.{ext}'
        with open(src, 'w') as f:
            for text, _ in cases:
                f.write(f'#if {text}\n#endif\n')
        r = subprocess.run([cpfe, std, '--no_code_gen', '--diag_error=pp_value_wraps', '--error_limit=1000000',
                            '--no_wrap_diagnostics', '--brief_diagnostics', src], capture_output=True, text=True, env=env, cwd=d)
        out = r.stdout + r.stderr
        errs = [(int(m.group(1)), m.group(2)) for m in
                (re.search(r'line (\d+)(?: \(col\. \d+\))?: error: (.*)', l) for l in out.splitlines()) if m]
        got = {n for n, t in errs if t.startswith('integer wraparound')}
        # Refused by another error of the line: a shift count outside the width, or (in C++) the front end's own error
        # for an operation out of range.
        counted = {n for n, t in errs if t.startswith('shift count is')
                   or t.startswith('integer operation result is out of range')}
        other = [(n, t) for n, t in errs if not t.startswith('integer wraparound') and n not in counted]
        missed = [(i, t) for i, (t, w) in enumerate(cases) if w and 2 * i + 1 not in got | counted]
        extra = [(i, t) for i, (t, w) in enumerate(cases) if not w and 2 * i + 1 in got | counted]
        ended = re.search(r'(\d+) errors? detected', out)
        print(f'{std}: {len(cases)} expressions, {sum(w for _, w in cases)} wrap, reported {len(got)}, refused by another '
              f'error {len(counted)}, missed {len(missed)}, reported without a wrap {len(extra)}, other errors {len(other)}, rc {r.returncode}, '
              f'{ended.group(0) if ended else "no error count"}')
        for kind, l in (('MISSED', missed), ('EXTRA', extra)):
            for i, t in l[:12]:
                print(f'  {kind} line {2 * i + 1}: #if {t}')
        if missed:
            ops = [re.findall(r' (<<|>>|[-+*/%]) ', t) for _, t in missed]
            print('  missed by operator:', {o: sum(1 for x in ops if x and x[-1] == o) for o in {x[-1] for x in ops if x}},
                  'negations', sum(1 for x in ops if not x))
        for l in other[:5]:
            print('  OTHER', l)
        total += 1
        bad += len(missed) + len(extra) + len(other)
print('DIFFERENCES', bad)
