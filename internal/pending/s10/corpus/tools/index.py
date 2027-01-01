# Expands groups.txt against the digest, checks every program is named once, writes the index.
import json, sys, os, re
rows = {r[0][:-2]: r[1] for r in json.load(open(sys.argv[1]))}
short = {'thr': 'T', 'atom': 'A', 'flt': 'F', 'uni': 'U', 'var': 'V'}
seen = {}
out = []
for line in open(sys.argv[2]):
    line = line.rstrip('\n')
    if not line:
        continue
    if line.startswith('## '):
        out.append('\n' + line)
        continue
    names, what = line.split('|', 1)
    d = ''
    items = []
    for n in names.split(','):
        if '/' in n:
            top = n.split('/')[0]
            if top in ('fields', 'void', 'frees', 'blind2', 'blind3', 'apple', 'runs', 'round6', 'round7', 'round8', 'round9', 'round10', 'round11', 'round12', 'round13', 'juliet', 'link', 'nolink', 'audit', 'tags'):
                if top == 'blind2':
                    d = 'blind2/p/'
                    n = n[len('blind2/p/'):]
                elif top in ('link', 'nolink'):
                    d = top + '/'
                    n = n[len(d):]
                else:
                    d = top + '/'
                    n = n[len(d):]
        key = d + n
        if key not in rows:
            # a bare name may be a program at the top level or of an earlier directory
            cands = [k for k in rows if k == n or k.endswith('/' + n)]
            if len(cands) != 1:
                print('UNKNOWN', key, cands, file=sys.stderr)
                continue
            key = cands[0]
            d = key[:-len(os.path.basename(key))]
        if key in seen:
            if what:
                print('TWICE', key, file=sys.stderr)
            continue
        seen[key] = 1
        fl = ''.join(short[f] for f in rows[key])
        items.append((key, fl))
    if not items:
        continue
    prev = None
    parts = []
    flags = {f for _, f in items}
    common = flags.pop() if len(flags) == 1 else None
    for key, fl in items:
        base = os.path.basename(key)
        dd = key[:-len(base)]
        s = (dd if dd != prev else '') + base
        prev = dd
        if common is None and fl:
            s += '*' + fl
        parts.append(s)
    tag = f' [{common}]' if common else ''
    out.append(f"- {','.join(parts)}{tag}: {what}" if what else f"- {','.join(parts)}{tag}")
missing = [k for k in rows if k not in seen]
print('missing', len(missing), missing, file=sys.stderr)
print('named', len(seen), file=sys.stderr)
print('\n'.join(out))
