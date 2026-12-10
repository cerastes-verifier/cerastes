import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
BAD = r'spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition'
EXP = r'expected\s+a\s+declaration'
EXTRA = r'extraneous\s+tokens\s+injected\s+after\s+statement'
DNA = r'attribute\s+"edg::r_ghost"\s+does\s+not\s+apply\s+here'
TWO = r'attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code'
DEP = r'the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+the\s+body\s+of\s+a\s+statement'
ATTR = r'spec-only\s+code\s+cannot\s+start\s+with\s+an\s+attribute'
TMPL = r'the\s+spec-only\s+code\s+of\s+attribute\s+"edg::r_ghost"\s+cannot\s+be\s+in\s+a\s+template'
def common(c):
    v = 'void' if c else ''
    return [
 ('A typedef is not a declaration of variables.', 'void f1(int x) {\n  [[edg::r_ghost(typedef int T1)]]; // E:' + DNA + '\n}'),
 ('A class definition with a variable declared by the same declaration.', 'void f2(int x) {\n  [[edg::r_ghost(struct S2 { int a; } s2 = { 1 })]]; // E:' + BAD + '\n}'),
 ('An enumeration definition with a variable declared by the same declaration.', 'void f3(int x) {\n  [[edg::r_ghost(enum E3 { A3 } e3 = A3)]]; // E:' + BAD + '\n}'),
 ('Two declarators.', 'void f4(int x) {\n  [[edg::r_ghost(int a4 = 1, b4 = 2)]]; // E:' + BAD + '\n}'),
 ('A declaration of a function.', 'void f5(int x) {\n  [[edg::r_ghost(void lm5(int))]]; // E:' + BAD + '\n}'),
 ('A statement that is not an expression.', 'void f6(int x) {\n  [[edg::r_ghost(if (x) { })]]; // E:' + BAD + '\n}'),
 ('A return statement.', 'void f7(int x) {\n  [[edg::r_ghost(return)]]; // E:' + BAD + '\n}'),
 ('A compound statement.', 'void f8(int x) {\n  [[edg::r_ghost({ x = 1; })]]; // E:' + BAD + '\n}'),
 ('A labeled statement: the attribute that marks the code does not apply to a label.', 'void f9(int x) {\n  [[edg::r_ghost(lbl9: x = 1)]]; // E:' + DNA + '\n}'),
 ('Two statements.', 'void f10(int x) {\n  [[edg::r_ghost(x = 1; x = 2)]]; // E:' + EXTRA + '\n}'),
 ('Code that starts with an attribute.', 'void f11(int x) {\n  [[edg::r_ghost([[gnu::unused]] int u11 = 1)]]; // E:' + ATTR + '\n}'),
 ('Code that starts with an attribute, at file scope.', '[[edg::r_ghost([[gnu::unused]] int u11b = 1)]]; // E:' + ATTR),
 ('As the dependent statement of an if.', 'void f12(int x) {\n  if (x) [[edg::r_ghost(x = 1)]]; // E:' + DEP + '\n}'),
 ('As the dependent statement of an else.', 'void f13(int x) {\n  if (x) { } else [[edg::r_ghost(x = 1)]]; // E:' + DEP + '\n}'),
 ('As the body of a for statement.', 'void f14(int x) {\n  for (int i = 0; i < x; ++i) [[edg::r_ghost(x = 1)]]; // E:' + DEP + '\n}'),
 ('As the body of a while statement.', 'void f15(int x) {\n  while (x) [[edg::r_ghost(x = 1)]]; // E:' + DEP + '\n}'),
 ('On a statement that is not a null statement.', 'void f16(int x) {\n  [[edg::r_ghost(x = 1)]] x = 2; // E:' + DNA + '\n}'),
 ('Two attributes that have spec-only code on one null statement.', 'void f17(int x) {\n  [[edg::r_ghost(x = 1), edg::r_ghost(x = 2)]]; // E:' + TWO + '\n}'),
 ('No code.', 'void f18(int x) {\n  [[edg::r_ghost()]]; // E:' + EXP + '\n}'),
    ]
cxx = common(False) + [
 ('A using-directive.', 'void f19(int x) {\n  [[edg::r_ghost(using namespace std)]]; // E:' + DNA + '\n}'),
 ('In the initialization statement of a for statement.', 'void f20(int x) {\n  for ([[edg::r_ghost(int w20 = 1)]]; x; ) { } // E:' + DNA + '\n}'),
 ('In a template.', 'template <class T> void f21(T x) {\n  [[edg::r_ghost(int g21 = 0)]]; // E:' + TMPL + '\n}\nvoid g21() { f21(1); }'),
 ('In a member function of a class template.', 'template <class T> struct S22 {\n  void m(T x) {\n    [[edg::r_ghost(int g22 = 0)]]; // E:' + TMPL + '\n  }\n};\nvoid g22() { S22<int>().m(1); }'),
 ('A structured binding.', 'struct P23 { int a; int b; };\nvoid f23(P23 p) {\n  [[edg::r_ghost(auto [a23, b23] = p)]]; // E:' + BAD + '\n}'),
]
build('GH-spec-only-block', '.sft.cpp', '--c++20 --instantiate=used', cxx,
      '[GH #?] Errors in spec-only code in a block',
      ['// The argument of an attribute whose signature is "(D)" on a null statement directly in a block is scanned as the',
       '// next statement of the block.  It has to be one expression statement or the declaration of one variable, and',
       '// nothing else.  Every case has its own diagnostic at its own line.'])
build('GH-spec-only-block-c', '.sft.c', '--c23', common(True),
      '[GH #?] Errors in spec-only code in a block in C',
      ['// The same as GH-spec-only-block in C23.'])
