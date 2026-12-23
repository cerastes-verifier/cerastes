#!/usr/bin/env python3
# usage (in the container): sft.py <bin dir: new|parent|c1..> files...  -- minimal run of fn/fp cases
import sys, re, subprocess, os, tempfile
B = {'new': '/edg/workspace/build/gcc/bin'}
tag = sys.argv[1]
bindir = B.get(tag, '/edg/workspace/.tmp/agent-fntype/bins/' + tag)
env = dict(os.environ, EDG_BASE='/edg/workspace/bases/docker/dev-env/gcc')
for f in sys.argv[2:]:
    f = os.path.abspath(f)
    text = open(f).read()
    hd = {}; rx = []
    for l in text.split('\n')[:60]:
        m = re.match(r'//(\w+):(.*)', l)
        if m:
            if m.group(1) == 'match_regex': rx.append(m.group(2))
            else: hd.setdefault(m.group(1), m.group(2).strip())
    if 'options_all' in hd: optsets = [hd['options_all'].split()]
    else: optsets = [o.split() for o in hd.get('options', '').split(':') if o] or [[]]
    cases = int(hd.get('cases', 1))
    ok = 0; bad = []
    for opts in optsets:
        for n in range(1, cases + 1):
            cmd = [bindir + '/cpfe', '--no_wrap_diagnostics'] + opts + ([] if '--il_display' in opts else ['--no_code_gen']) + ['-DTEST_NUMBER=%d' % n, f]
            with tempfile.TemporaryDirectory() as td:
                p = subprocess.run(cmd, capture_output=True, text=True, timeout=300, cwd=td, env=env)
            out = re.sub(r'@[0-9a-f]{3,}', '@XXXXXXXX', p.stdout + p.stderr)
            want_fail = hd.get('type') == 'fn'
            why = None
            if (p.returncode != 0) != want_fail: why = 'rc %d' % p.returncode
            else:
                for r in rx:
                    if not re.search(r, out, re.M): why = 'regex ' + r[:60]; break
            if why: bad.append((n, why, out))
            else: ok += 1
            if os.environ.get('SHOW'):
                print('case', n, opts, 'rc', p.returncode, '|', ' // '.join(l for l in out.split('\n') if 'error' in l or 'warning' in l)[:400])
    print('%-40s %d ok %d FAIL %s' % (os.path.basename(f), ok, len(bad), ' '.join('%d(%s)' % (n, w) for n, w, _ in bad)))
    if os.environ.get('V'):
        for n, w, o in bad: print('  case', n, w, '|', o[:900].replace('\n', ' / '))
