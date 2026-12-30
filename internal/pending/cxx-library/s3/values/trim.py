"""rows.txt -> rows.txt (trimmed) and rows-full.txt: in the program-structure section, a template argument list whose size
is 1 for every structure is dropped (traits, function objects), and at most two lists are kept for each (template,
structure)."""
import json, re, collections, shutil
shutil.copy('rows.txt', 'rows-full.txt')
vals = json.load(open('cmp0/values.json'))
ref = [vals['s16/gxx16-O0'], vals['libcxx/clang-libcxx-O0'], vals['s15/gxx15-O0']]
lines = open('rows.txt').read().split('\n')
start = next(i for i, l in enumerate(lines) if l.startswith('# each class template over a program structure'))
size = {}            # expr -> set of sizes over the libraries
for n in range(start, len(lines)):
    m = re.match(r'(?:\S+ )?sizeof (.*)$', lines[n])
    if m:
        size[m.group(1)] = {v[str(n + 1)] for v in ref if str(n + 1) in v}
def key(e):
    name = e[:e.index('<')]
    p = re.search(r'RowP\d+', e).group(0)
    shape = re.sub(r'RowP\d+', 'P', e[len(name):])
    return name, p, shape
by = collections.defaultdict(list)
for e, s in size.items():
    name, p, shape = key(e)
    by[name].append((p, shape, e, s))
keep = set()
order = ['<P>', '<int, P>', '<P, int>', '<P, 3>', '<char, P>', '<P, char>', '<P, P>']
for name, rs in by.items():
    live = [r for r in rs if r[3] != {1}]
    if not live:
        keep.add(sorted(rs, key=lambda r: (r[0] != 'RowP16', order.index(r[1]) if r[1] in order else 99, r[2]))[0][2])
        continue
    per = collections.defaultdict(list)
    for p, shape, e, s in live:
        per[p].append((order.index(shape) if shape in order else 99, e))
    for p, es in per.items():
        keep |= {e for _, e in sorted(es)[:2]}
out = lines[:start]
for n in range(start, len(lines)):
    l = lines[n]
    m = re.match(r'(?:\S+ )?(?:sizeof|alignof) (.*)$', l)
    if m and m.group(1) not in keep:
        continue
    out.append(l)
open('rows.txt', 'w').write('\n'.join(out).rstrip() + '\n')
print('templates', len(by), 'kept exprs', len(keep), 'of', len(size), 'lines', len(out), 'of', len(lines))
