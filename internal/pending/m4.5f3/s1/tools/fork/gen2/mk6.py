import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
def CT(n): return r'variable\s+"%s"\s+has\s+a\s+class\s+type\s+that\s+is\s+not\s+trivial:\s+a\s+spec-only\s+variable\s+cannot\s+have\s+a\s+constructor\s+or\s+a\s+destructor' % n
PRE = 'struct C0 { C0() { } };\nstruct E0 { ~E0() { } };\nstruct D0 { D0(int) { } ~D0() { } };\n'
cases = [
 ('A ghost local of a class type that has a constructor.', PRE + 'int f1() {\n  [[edg::r_ghost(C0 c1)]]; // E:' + CT('c1') + '\n  return 1;\n}'),
 ('A ghost local of a class type that has a destructor.', PRE + 'int f2() {\n  [[edg::r_ghost(E0 e2)]]; // E:' + CT('e2') + '\n  return 1;\n}'),
 ('A ghost local that is initialized by a constructor.', PRE + 'int f3() {\n  [[edg::r_ghost(D0 d3 = D0(4))]]; // E:' + CT('d3') + '\n  return 1;\n}'),
 ('A ghost local that is an array of a class type that has a destructor.', PRE + 'int f4() {\n  [[edg::r_ghost(E0 a4[2])]]; // E:' + CT('a4') + '\n  return 1;\n}'),
 ('A ghost variable of a class type that has a constructor, at file scope.', PRE + '[[edg::r_ghost(C0 c5)]]; // E:' + CT('c5')),
 ('A ghost variable of a class type that has a destructor, at namespace scope.', PRE + 'namespace N6 {\n  [[edg::r_ghost(E0 e6)]]; // E:' + CT('N6::e6') + '\n}'),
]
build('GH-spec-only-class-type', '.sft.cpp', '--c++20', cases,
      '[GH #?] A spec-only variable cannot have a constructor or a destructor',
      ['// A variable that spec-only code declares is not in the program that the back ends generate, but a class that has',
       '// a constructor or a destructor makes the front end construct it where it is declared and destroy it where its',
       '// scope ends, in code that is not spec-only.  Every case has its own diagnostic at its own line.'])
ok = [
 ('Trivial classes (aggregates) and arrays of them are fine.', 'struct P { int a; int b; };\nstruct Q { P p; int c; };\n[[edg::r_ghost(P gp = { 1, 2 })]];\n[[edg::r_ghost(P ga[2] = { })]];\nint f1(int x) {\n  [[edg::r_ghost(P p = { x, 2 })]];\n  [[edg::r_ghost(Q q = { { x, 1 }, 2 })]];\n  [[edg::r_ghost(p.a = q.c)]];\n  return x;\n}'),
]
build('GH-spec-only-class-type-ok', '.sft.cpp', '--c++20', ok,
      '[GH #?] A spec-only variable can have the type of an aggregate',
      ['// What stays accepted: a class type without a constructor or a destructor to call (and an array of one).'])
