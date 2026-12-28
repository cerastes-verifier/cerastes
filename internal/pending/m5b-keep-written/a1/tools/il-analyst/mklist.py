#!/usr/bin/env python3
"""The verified and `error` tests of a tree (tests/ and doc/modules/ROOT/examples/): one "path<TAB>mode<TAB>-D options"
line per run, header read as tests/README.md says (the leading // block; mode default c++20 for .cpp, c23 for .c)."""
import os, re, shlex, sys

W = sys.argv[1]
for base in ('tests', 'doc/modules/ROOT/examples'):
    for root, dirs, files in os.walk(os.path.join(W, base)):
        if '.harness-skip' in files:
            dirs[:] = []
            continue
        dirs.sort()
        for n in sorted(files):
            if not n.endswith(('.c', '.cpp')):
                continue
            p = os.path.join(root, n)
            want, modes, opts = False, [], []
            for line in open(p, errors='replace'):
                s = line.strip()
                if not s:
                    continue
                if not s.startswith('//'):
                    break
                s = s[2:].strip()
                if re.match(r'expect:\s*(verified\b|error\s)', s):
                    want = True
                m = re.match(r'mode:\s*(.*)', s)
                if m:
                    modes += [x.strip() for x in m.group(1).split(';')[0].split(',') if x.strip()]
                m = re.match(r'verify-options:\s*(.*)', s)
                if m:
                    opts += [shlex.quote(x) for x in shlex.split(m.group(1)) if x.startswith('-D')]
            if not want:
                continue
            for mode in modes or (['c++20'] if n.endswith('.cpp') else ['c23']):
                print('%s\t%s\t%s' % (p, mode, ' '.join(opts)))
