import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from libfp import build_fp
def mk(c):
    body = [
 '[[edg::r_ghost(void lemma(int n) { })]];',
 'void f(int x) {',
 '  [[edg::r_ghost(int g = x)]];',
 '  [[edg::r_ghost(g = g + 1)]];',
 '  [[edg::r_ghost(lemma(g))]];',
 '  {',
 '    [[edg::r_ghost(int h = 2)]];',
 '  }',
 '  switch (x) {',
 '    case 1:',
 '      [[edg::r_ghost(g = 7)]];',
 '      break;',
 '    default: ;',
 '  }',
 '  x = x + 1;',
 '}',
 ]
    checks = [
 ('varattr', 'g'), ('varattr', 'h'),
 ('pos', 'g', 'int g = x', 'g'), ('pos', 'h', 'int h = 2', 'h'),
 ('stmtdecl', 'int g = x', 'int g = x'),
 ('stmtdecl', 'int h = 2', 'int h = 2'),
 ('stmt', 'g = g + 1', 'g = g + 1'),
 ('stmt', 'lemma(g)', 'lemma(g)'),
 ('stmt', 'g = 7', 'g = 7'),
 ('entity', 'lemma', 'attr'),
 ]
    return body, checks
for c, ext, opts, nm, rem in ((False, '.sft.cpp', '--c++20 --no_il_lowering --il_display', 'GH-spec-only-block-ok', '[GH #?] Spec-only code in a block'),
                              (True, '.sft.c', '--c23 --no_il_lowering --il_display', 'GH-spec-only-block-ok-c', '[GH #?] Spec-only code in a block in C')):
    body, checks = mk(c)
    build_fp(nm, ext, opts, rem,
        ['// A null statement with an attribute whose signature is "(D)", directly in a block, is replaced by the code of',
         '// the attribute: a variable declared by it is the ordinary local variable, with a copy of the attribute on it',
         '// (its declaration statement has none), and an expression is the ordinary expression statement, with the',
         '// copy on it, at the positions of its own tokens.  The same inside a nested block and after a case label.'],
        body, checks)
