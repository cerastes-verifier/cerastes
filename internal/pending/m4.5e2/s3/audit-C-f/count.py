#!/usr/bin/env python3
# audit C-f (round C-e's count.py with the directory changed): for every run whose errors include the new text: the number of new-text errors against the number of applications of a quantified callee with an offset-looking argument in the source,
# whether each error's line is the line of such an application, and whether any other error or an exit status other than 2 came with it
import os, re, sys
sys.argv = [sys.argv[0]]
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'classify.py')).read().split("rows, exc = [], []")[0])
def app_lines(src):
    text = src
    callees, _ = quantified_offset(src)
    lines = []
    for ln, line in enumerate(text.splitlines(), 1):
        if line.lstrip().startswith('//'):
            continue
        l2 = re.sub(r'/\*.*?\*/', '', line)
        for name in callees:
            for m in re.finditer(r'\b%s\s*\(' % re.escape(name), l2):
                if re.search(r'CERASTES_PURE[\w\s\*]*$', l2[:m.start()]):
                    continue
                i, depth = m.end(), 1
                while i < len(l2) and depth:
                    depth += l2[i] == '('; depth -= l2[i] == ')'; i += 1
                inner = l2[m.end():i - 1]
                if any(re.search(r'[A-Za-z_\]\)]\s*\+|\+\s*[A-Za-z_(]|&\s*[A-Za-z_(]', a) and not re.fullmatch(r'\s*n\s*[+-]\s*\d+\s*', a) for a in split_args(inner)):
                    lines.append(ln)
    return sorted(lines)
tot = bad = 0
for sub in ('x', 'h', 'd', 'w', 'e', 'e2', 'e3'):
    for f in sorted(os.listdir(E + '/' + sub)):
        src = open('%s/%s/%s' % (E, sub, f)).read()
        for m in ('c23', 'c++20'):
            r = rc('%s/out/%s.%s.txt' % (E, f, m))
            if r is None or 'cannot be applied to a pointer at an offset' not in r[1]:
                continue
            new = sorted(int(x) for x in re.findall(r'line (\d+): error #cerastes-unsupported_expression: the application of', r[1]))
            other = [l for l in r[1].splitlines() if re.search(r'line \d+: (error|internal error|catastrophic)', l) and 'cannot be applied to a pointer at an offset' not in l]
            exp = app_lines(src)
            tot += 1
            if new != exp or other or r[0] != '2':
                bad += 1
                print('MISMATCH %s %s rc=%s new-text errors at %s, applications at %s, other errors %d' % (f, m, r[0], new, exp, len(other)))
print('runs with the new text:', tot, '| mismatches:', bad)
