import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
def mk(c):
    V = 'void' if c else ''
    return [
 ('A ghost local that code never refers to is not unreferenced.', 'int f1(int x) {\n  [[edg::r_ghost(int g1 = x)]];\n  return x;\n}'),
 ('A ghost local that is only written is not set but never used.', 'int f2(int x) {\n  [[edg::r_ghost(int g2 = 0)]];\n  [[edg::r_ghost(g2 = g2 + 1)]];\n  return x;\n}'),
 ('A ghost local in a block of a switch that a later case jumps over.', 'int f3(int x) {\n  switch (x) {\n    case 1:\n      [[edg::r_ghost(int g3 = 2)]];\n      [[edg::r_ghost(g3 = 3)]];\n      return 1;\n    case 2:\n      return 2;\n    default:\n      return 3;\n  }\n}'),
 ('A goto that jumps over a ghost local.', 'int f4(int x) {\n  if (x) goto done;\n  [[edg::r_ghost(int g4 = 2)]];\n  [[edg::r_ghost(g4 = 3)]];\n  x = x + 1;\n  done:\n  return x;\n}'),
 ('A goto that jumps back over a ghost local.', 'int f5(int x) {\n  again:\n  [[edg::r_ghost(int g5 = 2)]];\n  [[edg::r_ghost(g5 = 3)]];\n  if (--x > 0) goto again;\n  return x;\n}'),
 ('A lemma that nothing calls, and a ghost variable that nothing uses.', '[[edg::r_ghost(void lem6(int n) { })]];\n[[edg::r_ghost(int gv6 = 1)]];\nint f6(int x) {\n  return x;\n}'),
    ]
build('GH-spec-only-quiet', '.sft.cpp', '--c++20', mk(False),
      '[GH #?] No unreferenced or jump-over-initialization diagnostics for spec-only variables',
      ['// A spec-only variable is not in the program that is compiled without spec-only code: nothing is said about it',
       '// being unreferenced or only set (its uses are in spec-only code), and a jump over it (a case label of a switch, a',
       '// goto) is fine.  The test requires that the output has no warning and no error.'], quiet=True)
build('GH-spec-only-quiet-c', '.sft.c', '--c23', mk(True),
      '[GH #?] No unreferenced or jump-over-initialization diagnostics for spec-only variables in C',
      ['// The same as GH-spec-only-quiet in C23.'], quiet=True)
ctl = [
 ('An ordinary variable that is unreferenced still has its warning.', 'int f1(int x) {\n  int o1 = x; // N:warning:variable\\s+"o1"\\s+was\\s+declared\\s+but\\s+never\\s+referenced\n  [[edg::r_ghost(int g1 = x)]];\n  return x;\n}'),
 ('An ordinary variable that is only set still has its warning.', 'int f2(int x) {\n  int o2 = 0; // N:warning:variable\\s+"o2"\\s+was\\s+set\\s+but\\s+never\\s+used\n  o2 = x;\n  [[edg::r_ghost(int g2 = x)]];\n  return x;\n}'),
 ('A switch that a later case jumps into over an ordinary variable still has its warning.', 'int f3(int x) {\n  switch (x) { // N:warning:transfer\\s+of\\s+control\\s+bypasses\\s+initialization\\s+of:\n    case 1:\n      [[edg::r_ghost(int g3 = 2)]];\n      [[edg::r_ghost(g3 = 3)]];\n      int o3 = 3;\n      return o3;\n    case 2:\n      return 2;\n    default:\n      return 3;\n  }\n}'),
]
build('GH-spec-only-quiet-ordinary', '.sft.cpp', '--c++20', ctl,
      '[GH #?] The diagnostics about ordinary variables are as before',
      ['// The ordinary variables of the cases of GH-spec-only-quiet keep their warnings.'])
