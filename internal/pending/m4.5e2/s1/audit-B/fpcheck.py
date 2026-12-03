#!/usr/bin/env python3
"""audit B: re-emit (no Silicon) every program round A2 kept (built at e2-j2, before Flips P) with this build
(e2-jb1) and compare: .vpr byte-equal; each .map line equal after the Flips P clause is removed from the new line."""
import os, re, subprocess, sys
root = '/work/cerastes'
a2 = os.path.join(root, 'build/audit-A2')
out = os.path.join(root, 'build/audit-B/fp')
os.makedirs(out, exist_ok=True)
clause = re.compile(r', or (`[^`]*`|the pointer) may be one past the end of its object')
n = same_vpr = diff_vpr = map_ok = map_bad = clause_lines = missing = 0
bad = []
forms = {}
subscript_hits = []
for name in sorted(os.listdir(os.path.join(a2, 'out'))):
    if not name.endswith('.vpr'):
        continue
    stem = name[:-4]
    src, mode = stem.rsplit('.', 1)
    if not os.path.exists(os.path.join(a2, src)):
        continue
    n += 1
    new = os.path.join(out, name)
    subprocess.run(['build/cerastes', 'verify', 'build/audit-A2/' + src, '--std=' + mode,
                    '--keep-vpr=' + new, '--cerastes_verify_selftest=silicon_timeout'],
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, cwd=root)
    old = os.path.join(a2, 'out', name)
    if not os.path.exists(new):
        missing += 1; bad.append('missing ' + name); continue
    if open(old, 'rb').read() == open(new, 'rb').read():
        same_vpr += 1
    else:
        diff_vpr += 1; bad.append('vpr differs ' + name)
    om = open(old + '.map').read().splitlines()
    nm = open(new + '.map').read().splitlines()
    ok = len(om) == len(nm)
    for o, w in zip(om, nm):
        if o != w:
            clause_lines += 1
            m = clause.search(w)
            if m:
                forms[m.group(1) == 'the pointer'] = forms.get(m.group(1) == 'the pointer', 0) + 1
                if '[' in o.split('\t')[-1].split(' without')[0]:
                    subscript_hits.append(w[-160:])
            if clause.sub('', w) != o:
                ok = False
    if ok:
        map_ok += 1
    else:
        map_bad += 1; bad.append('map not explained ' + name)
print(f'programs {n}: vpr identical {same_vpr}, vpr differ {diff_vpr}, missing {missing}; maps explained {map_ok}, not {map_bad}; changed map lines {clause_lines}')
by_form = {}
print('clause forms (named, the pointer):', forms.get(False, 0), forms.get(True, 0)); print('changed lines whose place has a subscript:', len(subscript_hits)); [print('  ', h) for h in subscript_hits[:5]]
for b in bad[:30]:
    print(b)
