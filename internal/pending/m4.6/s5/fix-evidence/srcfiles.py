#!/usr/bin/env python3
"""Print the source-file record tree and the seq lookup entries of an --il_display dump (stdin or file)."""
import re, sys
txt = sys.stdin.read()
blocks = re.split(r'\n(?=file-scope [a-z-]+@)', txt)
files = {}
looks = []
order = []
for b in blocks:
    m = re.match(r'file-scope source-file@(\w+)\n', b)
    if m and 'first_seq_number' in b:
        d = {}
        for line in b.split('\n')[1:]:
            mm = re.match(r'(\w+):\s*(.*)$', line)
            if mm: d[mm.group(1)] = mm.group(2)
        d['addr'] = m.group(1); files[m.group(1)] = d; order.append(m.group(1)); continue
    m = re.match(r'file-scope seq-number-lookup-entry@(\w+)\n', b)
    if m:
        d = {}
        for line in b.split('\n')[1:]:
            mm = re.match(r'(\w+):\s*(.*)$', line)
            if mm: d[mm.group(1)] = mm.group(2)
        looks.append(d)
names = {}
def nm(v):
    m = re.search(r'source-file@(\w+)', v)
    return m.group(1) if m else None
def short(a):
    if a is None: return 'NULL'
    return 'R%d' % order.index(a)
def q(v):
    m = re.search(r'"(.*)"', v)
    return m.group(1).split('/')[-1] if m else v
for a in order:
    d = files[a]
    flags = [k for k in ('is_include_file','included_by_system_include','from_system_include_dir','top_level_file') if k in d or any(l.strip().startswith(k) for l in [])]
    print('%s file=%s full=%s seq=%s..%s line1=%s child=%s next=%s %s' % (short(a), q(d['file_name']), q(d['full_name']) if d['full_name']!='NULL' else 'NULL', d['first_seq_number'], d['last_seq_number'], d['first_line_number'], short(nm(d['first_child_file'])) if nm(d['first_child_file']) else '-', short(nm(d['next'])) if nm(d['next']) else '-', ' '.join(f for f in flags)))
print('lookup:')
for l in looks:
    print('  %s..%s line=%s -> %s' % (l['first'], l['last'], l['line_number'], short(nm(l['source_file']))))
