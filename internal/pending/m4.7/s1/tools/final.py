"""final.py: assemble the handoff and the status entry from their drafts and the values below; prints what is left."""
import re, json, pathlib
S = pathlib.Path('build/m4.7/s1')
v = json.loads((S / 'values.json').read_text())
def fill(t):
    for k, x in v.items():
        t = t.replace('@' + k + '@', x)
    return t
h = ''.join((S / f).read_text() for f in ('handoff-a.md', 'handoff-s4.md', 'handoff-b.md'))
(S / 'handoff-final.md').write_text(fill(h))
(S / 'status-final.md').write_text(fill((S / 'status-s1.md').read_text()))
for f in ('handoff-final.md', 'status-final.md'):
    t = (S / f).read_text()
    print(f, len(t.splitlines()), 'lines; left:', sorted(set(re.findall(r'@[A-Z]+@', t))))
