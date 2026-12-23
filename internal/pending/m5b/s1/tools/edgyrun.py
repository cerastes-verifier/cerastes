#!/usr/bin/env python3
# Runs *.sft.c[pp] tests the way EDG's harness traverses them (one case per
# option set of //options, then cases without options up to //cases;
# //options_all for every case; TEST_NUMBER = the case), with the harness's
# recording format.  CPFE_DIR, EDG_TREE; CPP=1: cpfe-cp.
# --record: write .NAME.rto/default.N.1.txt and default.N.matches.txt
# --compare DIR: print the cases whose output differs from the recording in the
# test's own .rto directory
import os, re, shlex, subprocess, sys, tempfile, shutil

args = sys.argv[1:]
record = '--record' in args
compare = '--compare' in args
dump = None
if '--dump' in args:
    i = args.index('--dump'); dump = args[i + 1]; del args[i:i + 2]
files = [a for a in args if not a.startswith('--')]
tree = os.environ['EDG_TREE']
binp = os.path.join(os.environ['CPFE_DIR'], 'cpfe-cp' if os.environ.get('CPP') else 'cpfe')
env = dict(os.environ, EDG_BASE=tree + '/bases/docker/dev-env/gcc')

def header(text):
    hd, rx = {}, []
    for l in text.split('\n'):
        if not l.startswith('//'):
            break
        m = re.match(r'//(\w+):(.*)', l)
        if m:
            if m.group(1) == 'match_regex':
                rx.append(m.group(2))
            else:
                hd.setdefault(m.group(1), m.group(2).strip())
    return hd, rx

failures = 0
for f in files:
    f = os.path.abspath(f)
    text = open(f).read()
    hd, rx = header(text)
    base = shlex.split(hd.get('options_all', ''))
    sets = [shlex.split(o) for o in hd['options'].split(':')] if 'options' in hd else []
    ncases = int(hd.get('cases', '1'))
    cases = list(sets)
    while len(cases) < ncases:
        cases.append([])
    name = os.path.basename(f)
    stem = name[:name.index('.sft.')]
    rto = os.path.join(os.path.dirname(f), '.%s.rto' % stem)
    ext = os.path.splitext(name)[1]
    ok, bad = 0, []
    for n, opts in enumerate(cases, 1):
        with tempfile.TemporaryDirectory() as td:
            tname = 'Test_name.c'
            shutil.copy(f, os.path.join(td, tname))
            cmdargs = ['-DTEST_NUMBER=%d' % n] + base + opts + [tname]
            cg = [] if '--il_display' in cmdargs else ['--no_code_gen']
            p = subprocess.run([binp] + cg + ['--no_wrap_diagnostics'] + cmdargs, capture_output=True, text=True, cwd=td, env=env, timeout=300)
        out = re.sub(r'@[0-9a-f]{3,}', '@XXXXXXXX', p.stdout + p.stderr)
        body = 'fe_only ' + ' '.join(cmdargs) + '\n' + out
        want_fail = hd.get('type') == 'fn'
        why = None
        if p.returncode not in (0, 2) or (p.returncode != 0) != want_fail:
            why = 'rc %d' % p.returncode
        matches, missing = '', False
        for r in rx:
            found = [m for m in re.finditer(r, out, re.MULTILINE)]
            if not found:
                missing = True
                matches += 'No matches for "%s"!\n' % r
                continue
            matches += 'Matches for "%s":\n' % r
            for m in found:
                matches += '  <%s\n' % ('-' * 77)
                for line in m.group(0).split('\n'):
                    matches += '  %s\n' % line
                matches += '  %s>\n' % ('-' * 77)
        if missing and not why:
            why = 'regex'
        if why:
            bad.append((n, why, out))
        else:
            ok += 1
        if dump:
            os.makedirs(dump, exist_ok=True)
            open(os.path.join(dump, '%s.%d.txt' % (stem, n)), 'w').write(body)
        if record:
            os.makedirs(rto, exist_ok=True)
            open(os.path.join(rto, 'default.%d.1.txt' % n), 'w').write(body)
            if rx:
                open(os.path.join(rto, 'default.%d.matches.txt' % n), 'w').write(matches)
        if compare:
            for fn, new in (('default.%d.1.txt' % n, body), ('default.%d.matches.txt' % n, matches)):
                path = os.path.join(rto, fn)
                if os.path.exists(path):
                    if open(path).read() != new:
                        print('DIFF', name, fn)
                elif not (fn.endswith('matches.txt') and not rx):
                    print('NOREC', name, fn)
    failures += len(bad)
    print('%-48s %d ok %d FAIL %s' % (name, ok, len(bad), ' '.join('%d(%s)' % (n, w) for n, w, _ in bad)))
    if os.environ.get('V'):
        for n, w, o in bad:
            print('  case', n, w, '|', o[:600].replace('\n', ' / '))
print('failures:', failures)
