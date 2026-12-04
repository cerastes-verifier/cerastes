#!/usr/bin/env python3
# audit C-f item 3: in the kept Viper of every accepted probe whose unnamed argument is an element address (rows), every quantifier with a binder q<n> (the form the lowering gives a
# quantified clause and an application's rows) is taken as a sub-expression (to its closing parenthesis or the end of the line) and searched for a variable other than the named array `a`,
# the loop counter and the integers: the unnamed argument's root must not occur in any
import re, os, collections, sys
tot = 0; hits = collections.Counter(); files = 0
D = sys.argv[1] if len(sys.argv) > 1 else 'A/vpr'
for f in sorted(os.listdir(D)):
    if not f.endswith('.vpr'):
        continue
    if not re.match(r'(e\d|i\d|o\d|p02|a04|a07|a11|a12|d03|d05|d09|d10|d12|d13|f0|f2|k01)', f):
        continue
    files += 1
    for line in open(os.path.join(D, f)).read().splitlines():
        if re.match(r'\s*(function|method) ', line):
            continue
        for m in re.finditer(r'forall q\d+: Int', line):
            s = m.start()
            if s > 0 and line[s - 1] == '(':
                depth, i = 1, s
                while i < len(line) and depth:
                    depth += line[i] == '('; depth -= line[i] == ')'; i += 1
                sub = line[s:i]
            else:
                sub = line[s:]
            tot += 1
            names = set(re.findall(r'(?<![.\w])(?:v|p|ga)_[A-Za-z0-9]+__\d+|GB_[A-Za-z0-9_]+', sub))
            other = sorted(n for n in names if not re.match(r'[vp]_a__\d+$', n) and not re.match(r'[vp]_(i|n|k)__\d+$', n))
            if other:
                hits[(f, tuple(other))] += 1
print('files', files, '| quantifiers with a binder q<n>', tot, '| with a variable other than a, i, n, k inside:', sum(hits.values()))
for k, v in sorted(hits.items()):
    print('  ', k, v)
