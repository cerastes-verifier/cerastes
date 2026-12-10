#!/usr/bin/env python3
import random, subprocess, os, re, sys, tempfile
D = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork'
F = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3-fork'
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/clang')
seed = int(sys.argv[1]); n = int(sys.argv[2])
random.seed(seed)
base = '''[[edg::r_ghost(void lemma(int n) { int k = n + 1; if (k) { k = 2; } (void)k; })]];
[[edg::r_ghost(int gl = 3)]];
void f(int x) {
  [[edg::r_ghost(int g = x * 2)]];
  { [[edg::r_ghost(g = g + 1)]]; }
  [[edg::r_ghost(lemma(g))]];
  x = x + 1;
}
namespace N { [[edg::r_ghost(void l2(int a) { l2(a); })]]; }
'''
toks = re.findall(r'\[\[|\]\]|[A-Za-z_]\w*|\d+|\S', base)
extra = ['(', ')', '{', '}', ';', '[[', ']]', ',', 'int', 'void', 'if', 'return', '=', 'edg::r_ghost', 'using', 'template', '<', '>', 'x', 'g', 'lemma', ':', '::', 'struct', 'typedef', '"s"', 'auto', 'class', 'namespace']
bad = 0
for i in range(n):
    t = list(toks)
    for _ in range(random.choice([1, 1, 2, 3])):
        op = random.choice(['del', 'dup', 'ins', 'swap'])
        k = random.randrange(len(t))
        if op == 'del': del t[k]
        elif op == 'dup': t.insert(k, t[k])
        elif op == 'ins': t.insert(k, random.choice(extra))
        else:
            j = random.randrange(len(t)); t[k], t[j] = t[j], t[k]
    src = ' '.join(t).replace(' ; ', ';\n').replace('{ ', '{\n')
    for lang, ext, variant in (('--c++20', 'cpp', 'fe'), ('--c23', 'c', 'fe'), ('--c++20', 'cpp', 'gen'), ('--c23', 'c', 'gen'), ('--c++20', 'cpp', 'cp'), ('--c23', 'c', 'cp')):
        with tempfile.TemporaryDirectory(dir=D + '/scratch') as td:
            p = os.path.join(td, 'z.' + ext)
            open(p, 'w').write(src)
            try:
                if variant == 'fe': cmd = [D + '/stock/bin/cpfe', '--clang_version=210108', '--no_code_gen', lang, p]
                elif variant == 'gen': cmd = [D + '/stock/bin/cpfe', '--clang_version=210108', lang, p]
                else: cmd = [D + '/stock/bin/cpfe-cp', '--clang_version=210108', '--gen_c_file_name=' + td + '/out.' + ext, lang, p]
                r = subprocess.run(cmd, capture_output=True, text=True, timeout=20, env=env, cwd=td)
                out = r.stdout + r.stderr
                if r.returncode not in (0, 2, 4) or 'Internal error' in out or 'internal error' in out or r.returncode < 0:
                    bad += 1
                    keep = '%s/fuzz/bad-%d-%d.%s' % (D, seed, i, ext)
                    open(keep, 'w').write(src)
                    print('BAD rc', r.returncode, keep, out[:200].replace('\n', ' / '))
            except subprocess.TimeoutExpired:
                bad += 1
                keep = '%s/fuzz/hang-%d-%d.%s' % (D, seed, i, ext)
                open(keep, 'w').write(src)
                print('HANG', keep)
print('seed', seed, 'runs', 6 * n, 'bad', bad)
