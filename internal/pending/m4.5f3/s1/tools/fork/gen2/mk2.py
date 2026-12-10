import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
BAD = r'spec-only\s+code\s+must\s+be\s+a\s+declaration\s+of\s+variables,\s+an\s+expression\s+or\s+a\s+function\s+definition'
EXP = r'expected\s+a\s+declaration'
EXTRA = r'extraneous\s+tokens\s+injected\s+after\s+declaration'
TWO = r'attribute\s+"edg::r_ghost"\s+cannot\s+be\s+written\s+with\s+another\s+attribute\s+that\s+has\s+spec-only\s+code'
def redecl(n): return r'function\s+"%s"\s+was\s+declared\s+before:\s+spec-only\s+code\s+cannot\s+redeclare\s+it' % n
def common(c):
    v = 'void' if c else ''
    return [
 ('A typedef is not a declaration of variables.', '[[edg::r_ghost(typedef int T1)]]; // E:' + BAD),
 ('A class definition, with a variable declared by the same declaration.', '[[edg::r_ghost(struct S2 { int a; } s2 = { 1 })]]; // E:' + BAD),
 ('An enumeration definition, with a variable declared by the same declaration.', '[[edg::r_ghost(enum E3 { A3 } e3 = A3)]]; // E:' + BAD),
 ('A class definition.', '[[edg::r_ghost(struct S4 { int a; })]]; // E:' + BAD),
 ('Two declarators.', '[[edg::r_ghost(int a5 = 1, b5 = 2)]]; // E:' + BAD),
 ('A declaration of a function without its definition.', '[[edg::r_ghost(void lem6(int))]]; // E:' + BAD),
 ('An expression is not a declaration at file scope.', '[[edg::r_ghost(1 + 2)]]; // E:' + EXP),
 ('A static assertion.', '[[edg::r_ghost(static_assert(1))]]; // E:' + BAD),
 ('Two declarations.', '[[edg::r_ghost(int a9 = 1; int b9 = 2)]]; // E:' + EXTRA),
 ('A function declared before: the code does not redeclare it.', 'void lem10(int);\n[[edg::r_ghost(void lem10(int n) { })]]; // E:' + redecl('lem10')),
 ('A variable declared before: the code does not redeclare it.', 'extern int v11;\n[[edg::r_ghost(int v11 = 1)]]; // E:variable\\s+"v11"\\s+was\\s+declared\\s+before:\\s+spec-only\\s+code\\s+cannot\\s+redeclare\\s+it'),
 ('Two attributes that have spec-only code on one attribute-declaration.', '[[edg::r_ghost(int a12), edg::r_ghost(int b12)]]; // E:' + TWO),
 ('No tokens.', '[[edg::r_ghost()]]; // E:' + EXP),
    ]
cxx = common(False) + [
 ('A using-directive.', '[[edg::r_ghost(using namespace std)]]; // E:' + BAD),
 ('A namespace definition.', '[[edg::r_ghost(namespace M14 { })]]; // E:' + BAD),
 ('A linkage specification.', '[[edg::r_ghost(extern "C" { })]]; // E:' + BAD),
 ('A template.', '[[edg::r_ghost(template <class T> void t16(T) { })]]; // E:' + BAD),
 ('In a class the attribute-declaration is not spec-only code.', 'struct S17 {\n  [[edg::r_ghost(int m = 0)]]; // E:attributes\\s+ignored\\s+here\n};'),
]
build('GH-spec-only-file', '.sft.cpp', '--c++20', cxx,
      '[GH #?] Errors in spec-only code at file and namespace scope',
      ['// The argument of an attribute whose signature is "(D)" is scanned where the attribute stands alone: an',
       '// attribute-declaration at file or namespace scope.  It has to be one function definition or the declaration',
       '// of one variable that was not declared before, and nothing else.  Every case has its own diagnostic at its',
       '// own line.'])
build('GH-spec-only-file-c', '.sft.c', '--c23', common(True),
      '[GH #?] Errors in spec-only code at file scope in C',
      ['// The same as GH-spec-only-file in C23, where the attribute-declaration at file scope is new.'])
