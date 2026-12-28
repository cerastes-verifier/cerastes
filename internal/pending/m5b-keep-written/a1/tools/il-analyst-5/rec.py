#!/usr/bin/env python3
"""rec.py DISPLAY NAME [depth]: the record of the variable NAME and the records it reaches through constant/expr fields."""
import re, sys
text = open(sys.argv[1], errors='replace').read()
recs = {}
for m in re.finditer(r'^(?:file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)\n(.*?)(?=^(?:file|func)-scope [a-z0-9\-]+@|\Z)', text, re.M | re.S):
    recs[m.group(2)] = (m.group(1), m.group(3).rstrip())
seen = set()
def show(a, depth):
    if a in seen or a not in recs:
        return
    seen.add(a)
    k, b = recs[a]
    print('=== %s@%s' % (k, a))
    print('\n'.join(l for l in b.split('\n') if not re.match(r'^(next|source_corresp\.(parent|assoc|trans|source_sequence)|  (end|specifiers|identifier|type_bits))', l)))
    if depth <= 0:
        return
    for m in re.finditer(r'^ *(initializer|constant|expr|operands|first|last|variant\.constant|first_constant|last_constant|constant_list|next_constant|next|aggregate_value)[\w.]*: +(?:file|func)-scope (constant|expr-node)@([0-9a-f]+)', b, re.M):
        show(m.group(3), depth - 1)
name = sys.argv[2]
for a, (k, b) in list(recs.items()):
    if k == 'variable' and re.search(r'name: +"%s"' % re.escape(name), b):
        show(a, int(sys.argv[3]) if len(sys.argv) > 3 else 4)
