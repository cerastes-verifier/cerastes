#!/usr/bin/env python3
# usage: pp.py [-b bindir] [-x extra] 'expr' ...   : each expr in #if, C23 and C++20, cerastes-like flags; EDG vs gcc vs clang
import sys, os, subprocess, tempfile, re
A = '/tmp/claude-1000/s/459125290560/scratchpad/audit-i'
F = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-i'
bind = A + '/bin'
args = sys.argv[1:]
extra = []
pre = ''
while args and args[0] in ('-b', '-x', '-p', '-n'):
    if args[0] == '-b': bind = args[1]; args = args[2:]
    elif args[0] == '-x': extra += args[1].split(); args = args[2:]
    elif args[0] == '-p': pre = args[1].replace('\\n', '\n') + '\n'; args = args[2:]
    elif args[0] == '-n': NOCER = True; args = args[1:]
CER = [] if 'NOCER' in globals() else ['--diag_suppress=61,62,63,39,179,68,69,188,546,940,1305,2803', '--diag_error=pp_value_wraps']
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/gcc')
def edg(src, lang):
    with tempfile.TemporaryDirectory() as td:
        fn = os.path.join(td, 't.c' if lang == 'c' else 't.cpp')
        open(fn, 'w').write(src)
        cmd = [bind + '/cpfe', '--c23' if lang == 'c' else '--c++20', '--no_code_gen', '--no_wrap_diagnostics', '--display_error_number', '--clang_version=210108'] + CER + extra + [fn]
        p = subprocess.run(cmd, capture_output=True, text=True, cwd=td, env=env, timeout=60)
        out = p.stdout + p.stderr
    tv = ''.join(sorted(set(re.findall(r'directive:\s*RES_([TF])', out))))
    diags = re.findall(r'(remark|warning|error|catastrophic error) #(\d+)(-D)?', out)
    ds = ' '.join('%s%s%s' % (k[0].upper(), n, d) for k, n, d in diags if not (n in ('1105',)))
    return tv or '-', ds, p.returncode, out
def nat(cc, src, lang):
    std = '-std=c23' if lang == 'c' else '-std=c++20'
    p = subprocess.run([cc, '-x', 'c' if lang == 'c' else 'c++', std, '-E', '-P', '-w', '-'], input=src, capture_output=True, text=True, timeout=60)
    m = re.findall(r'RES_([TF])', p.stdout)
    return (''.join(m) or '-') + ('' if p.returncode == 0 else '!')
for e in args:
    srcE = pre + '#if %s\n#warning RES_T\n#else\n#warning RES_F\n#endif\n' % e
    srcN = pre + '#if %s\nRES_T\n#else\nRES_F\n#endif\n' % e
    row = []
    for lang in ('c', 'cpp'):
        tv, ds, rc, out = edg(srcE, lang)
        g = nat('gcc' if lang == 'c' else 'g++', srcN, lang)
        c = nat('clang-21' if lang == 'c' else 'clang++-21', srcN, lang)
        ds2 = ds.replace('W1105', '').strip()
        hard = rc != 0
        flag = ''
        if not hard and (tv != g.rstrip('!') or tv != c.rstrip('!')): flag = '  <<<<< SILENT DIFF'
        row.append('%-3s edg=%s rc=%d [%s] gcc=%s clang=%s%s' % (lang, tv, rc, ds2, g, c, flag))
        if os.environ.get('V'): print(out)
    print('%-44s | %s | %s' % (e, row[0], row[1]))
