#!/usr/bin/env python3
"""orig.py DISPLAY: every constant record that holds an `origin:` line, as kind/type/value (one per line, sorted)."""
import re, sys
t = open(sys.argv[1], errors='replace').read()
out = []
for m in re.finditer(r'^(?:file|func)-scope constant@[0-9a-f]+\n(.*?)(?=^(?:file|func)-scope |\Z)', t, re.M | re.S):
    b = m.group(1)
    if not re.search(r'^origin:', b, re.M):
        continue
    g = lambda k: (re.search(r'^%s: +(.*)$' % k, b, re.M) or [None, ''])[1]
    ty = re.sub(r'@[0-9a-f]+', '@X', g('type'))
    out.append('%s | %s | %s | %s | expr=%s' % (g('kind'), ty, g('value') or g('integer_value'), g('origin'), bool(re.search(r'^expr:', b, re.M))))
print('\n'.join(sorted(out)))
