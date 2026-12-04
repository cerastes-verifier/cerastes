#!/usr/bin/env python3
# audit C-c: compare each staged test's outputs (st-out/) with its `// expect:` rows: verified; error <category> @ L<n>; rejected <tag> @ L<n>
import re, os, glob, collections
A = os.path.dirname(os.path.abspath(__file__))
ok = bad = 0
for src in sorted(glob.glob(os.path.join(A, 'st-src', '*'))):
    b = os.path.basename(src)
    head = open(src).read()
    exp_err = collections.Counter(); exp_rej = collections.Counter(); exp_ver = False
    for m in re.finditer(r'^// expect: (.*)$', head, re.M):
        e = m.group(1).strip()
        if e == 'verified': exp_ver = True
        elif e.startswith('error '):
            mm = re.match(r'error (\S+) @ L(\d+)', e); exp_err[(mm.group(1), int(mm.group(2)))] += 1
        elif e.startswith('rejected '):
            mm = re.match(r'rejected (\S+) @ L(\d+)', e); exp_rej[(mm.group(1), int(mm.group(2)))] += 1
    for o in sorted(glob.glob(os.path.join(A, 'st-out', b + '.*.out'))):
        mode = o[len(os.path.join(A, 'st-out', b)) + 1:-4]
        t = open(o).read()
        rc = (re.findall(r'exit=(\d+)', t) or ['?'])[-1]
        tm = (re.findall(r'time=(\d+)s', t) or ['?'])[-1]
        got_err = collections.Counter((m.group(2), int(m.group(1))) for m in re.finditer(r'^[^\n:"]*:(\d+): error: ([a-z-]+):', t, re.M))
        got_rej = collections.Counter((m.group(2), int(m.group(1))) for m in re.finditer(r'^"[^"]*", line (\d+): error #([A-Za-z0-9_-]+)', t, re.M))
        if rc == '0': good = exp_ver and not exp_err and not exp_rej
        elif rc == '1': good = (not exp_ver) and got_err == exp_err and not exp_rej
        elif rc == '2': good = (not exp_ver) and got_rej == exp_rej and not exp_err
        else: good = False
        if good: ok += 1
        else:
            bad += 1
            print(f'MISMATCH {b} {mode} rc={rc} time={tm}s exp: ver={exp_ver} err={sorted(exp_err.items())} rej={sorted(exp_rej.items())} got: err={sorted(got_err.items())} rej={sorted(got_rej.items())}')
print(f'{ok} runs match, {bad} do not')
