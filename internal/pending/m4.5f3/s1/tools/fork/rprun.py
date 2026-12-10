#!/usr/bin/env python3
# usage: rprun.py <cpfe-bin> <cpfe-cp-bin> test... : emulates edgy's rp type for the C and the C++ generating back ends:
# runs the front end (writes name.int.c), compiles that with clang and runs it; same for the cp_gen_be output.
import sys, subprocess, os, tempfile, re, shutil
D = os.path.dirname(os.path.abspath(__file__))
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
cpfe, cpcp = os.path.abspath(sys.argv[1]), os.path.abspath(sys.argv[2])
for t in sys.argv[3:]:
    hd = {}
    for l in open(t).read().split('\n')[:30]:
        m = re.match(r'//(\w+):(.*)', l)
        if m: hd[m.group(1)] = m.group(2).strip()
    opts = hd.get('options_all', '').split()
    cxx = t.endswith('.cpp')
    std = '-std=c++20' if cxx else '-std=c23'
    for mode in ('c_gen', 'cp_gen'):
        with tempfile.TemporaryDirectory(dir=D + '/scratch') as td:
            src = os.path.join(td, os.path.basename(t))
            shutil.copy(t, src)
            if mode == 'c_gen':
                p = subprocess.run([cpfe, '--clang_version=210108'] + opts + [src], capture_output=True, text=True, env=env, cwd=td)
                gen = src.rsplit('.', 1)[0] + '.int.c'
                cc = ['clang', '-w', '-x', 'c', '-std=gnu11', gen]
            else:
                gen = os.path.join(td, 'out' + ('.cpp' if cxx else '.c'))
                p = subprocess.run([cpcp, '--clang_version=210108', '--gen_c_file_name=' + gen] + opts + [src], capture_output=True, text=True, env=env, cwd=td)
                cc = ['clang++' if cxx else 'clang', '-w', std, gen]
            if p.returncode > 1 or not os.path.exists(gen):
                print('FAIL', os.path.basename(t), mode, 'front end', p.returncode, p.stdout[-200:], p.stderr[-200:]); continue
            exe = os.path.join(td, 'a.out')
            c = subprocess.run(cc + ['-o', exe], capture_output=True, text=True)
            if c.returncode != 0:
                print('FAIL', os.path.basename(t), mode, 'compile:', c.stderr[:200].replace('\n', ' / ')); continue
            r = subprocess.run([exe])
            print(('ok  ' if r.returncode == 0 else 'FAIL'), os.path.basename(t), mode, 'exit', r.returncode)
