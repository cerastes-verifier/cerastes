import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from libfp import build_fp
ATTR = r'^kind:\s+registered\nnext:\s+NULL\nfamily:\s+std\nsyntactic_location:\s+prefix\nname:\s+file-scope other-text@X+: "r_ghost"\nnamespace_name:\s+file-scope other-text@X+: "edg"'
def mk(c):
    body = [
 '[[edg::r_ghost(void lemma(int n) { })]];',
 '[[edg::r_ghost(int gv = 3)]];',
 'int real = 1;',
 ]
    if not c:
        body += [
 'namespace N {',
 '  [[edg::r_ghost(int nv = 4)]];',
 '  [[edg::r_ghost(void nlem(int n) { })]];',
 '}',
 'extern "C" {',
 '  [[edg::r_ghost(void clem(int n) { })]];',
 '}',
        ]
    checks = [
 ('entity', 'lemma', 'attr'), ('entity', 'gv', 'attr'), ('entity', 'real', 'none'),
 ('pos', 'lemma', 'lemma(int n)', 'lemma'), ('pos', 'gv', 'gv = 3', 'gv'),
 ('regex', ATTR),
 ]
    if not c:
        checks += [('entity', 'nv', 'attr'), ('entity', 'nlem', 'attr'), ('entity', 'clem', 'attr'),
                   ('pos', 'nv', 'nv = 4', 'nv'), ('pos', 'nlem', 'nlem(int n)', 'nlem'), ('pos', 'clem', 'clem(int n)', 'clem')]
    return body, checks
for c, ext, opts, nm, rem in ((False, '.sft.cpp', '--c++20 --no_il_lowering --il_display', 'GH-spec-only-file-ok', '[GH #?] Spec-only code at file and namespace scope'),
                              (True, '.sft.c', '--c23 --no_il_lowering --il_display', 'GH-spec-only-file-ok-c', '[GH #?] Spec-only code at file scope in C')):
    body, checks = mk(c)
    build_fp(nm, ext, opts, rem,
        ['// What the argument of a spec-only attribute declares at file scope is the ordinary function or variable it is',
         '// (a lemma, a ghost variable), at the position of its own name, with a copy of the attribute on it; an',
         '// ordinary variable has none.' + (' The same in a namespace and in a linkage specification.' if not c else '')],
        body, checks)
