#!/usr/bin/env python3
"""digest.py: stdin = driver output; prints '<file>:<line>:<tag> ...' for every error diagnostic, else the first other line."""
import re, sys
t = sys.stdin.read()
errs = re.findall(r'^"([^"]*)", line (\d+): error #([A-Za-z_0-9-]+)', t, re.M)
if errs:
    print(' '.join('%s:%s:%s' % (f.split('/')[-1], l, g.replace('cerastes-', '')) for f, l, g in errs))
else:
    m = [l for l in t.splitlines() if l.strip() and not l.startswith(' ')]
    print('(no error diagnostic) ' + (m[-1] if m else ''))
