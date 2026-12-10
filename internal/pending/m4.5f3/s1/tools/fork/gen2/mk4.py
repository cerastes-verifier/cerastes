import sys
sys.path.insert(0, '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f3/build/m4.5f3/s1/edg-fork/gen2')
from lib import build
def NV(n): return r'variable\s+"%s"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code' % n
def NF(n): return r'function\s+"%s(\(.*\))?"\s+is\s+spec-only:\s+its\s+name\s+can\s+only\s+be\s+used\s+in\s+spec-only\s+code' % n
def RD(kind, n): return r'%s\s+"%s(\(.*\))?"\s+is\s+spec-only:\s+it\s+cannot\s+be\s+declared\s+again\s+in\s+code' % (kind, n)
def common(c):
    V = 'void' if c else ''
    f = lambda name, params='': 'void %s(%s)' % (name, params or V)
    return [
 ('sizeof of a ghost local.', f('f1') + ' {\n  [[edg::r_ghost(int g1 = 0)]];\n  unsigned long z = sizeof g1; (void)z; // E:' + NV('g1') + '\n}'),
 ('A read of a ghost local.', f('f2') + ' {\n  [[edg::r_ghost(int g2 = 0)]];\n  int y = g2; (void)y; // E:' + NV('g2') + '\n}'),
 ('A write of a ghost local.', f('f3') + ' {\n  [[edg::r_ghost(int g3 = 0)]];\n  g3 = 1; // E:' + NV('g3') + '\n}'),
 ('A call of a lemma.', '[[edg::r_ghost(void lem4(int n) { })]];\n' + f('f4') + ' {\n  lem4(1); // E:' + NF('lem4') + '\n}'),
 ('The address of a lemma.', '[[edg::r_ghost(void lem5(int n) { })]];\n' + f('f5') + ' {\n  void (*p)(int) = &lem5; (void)p; // E:' + NF('lem5') + '\n}'),
 ('The name of a lemma as a function pointer value.', '[[edg::r_ghost(void lem6(int n) { })]];\n' + f('f6') + ' {\n  void (*p)(int) = lem6; (void)p; // E:' + NF('lem6') + '\n}'),
 ('An array bound.', f('f7') + ' {\n  [[edg::r_ghost(int g7 = 0)]];\n  int a[sizeof(g7)]; (void)a; // E:' + NV('g7') + '\n}'),
 ('A case label.', f('f8', 'int x') + ' {\n  [[edg::r_ghost(int g8 = 0)]];\n  switch (x) { case sizeof(g8): break; default: break; } // E:' + NV('g8') + '\n}'),
 ('A static assertion.', f('f9') + ' {\n  [[edg::r_ghost(int g9 = 0)]];\n  static_assert(sizeof(g9) == sizeof(int), ""); // E:' + NV('g9') + '\n}'),
 ('A ghost variable at file scope in an initializer.', '[[edg::r_ghost(int gv10 = 3)]];\nint use10 = gv10; // E:' + NV('gv10')),
 ('A ghost variable in the default argument of a function.', '[[edg::r_ghost(int gv11 = 3)]];\nvoid f11(int x = gv11); // E:' + NV('gv11') if not c else '[[edg::r_ghost(int gv11 = 3)]];\nint use11 = sizeof(gv11); // E:' + NV('gv11')),
 ('Overload resolution that would choose the spec-only function.' if not c else 'A ghost variable hides an enumerator in an array bound.',
  ('[[edg::r_ghost(void lem12(int n) { })]];\nvoid lem12(long);\nvoid f12() {\n  lem12(1); // E:' + NF('lem12') + '\n}') if not c else
  ('enum { K12 = 1 };\nvoid f12(void) {\n  [[edg::r_ghost(int K12 = 0)]];\n  int a[K12]; (void)a; // E:' + NV('K12') + '\n}')),
 ('An ordinary declaration of a spec-only function.', '[[edg::r_ghost(void lem13(int n) { })]];\nvoid lem13(int); // E:' + RD('function', 'lem13')),
 ('An ordinary declaration of a spec-only variable.', '[[edg::r_ghost(int gv14 = 1)]];\nextern int gv14; // E:' + RD('variable', 'gv14')),
 ('An ordinary definition of a spec-only function is the redefinition that it is.', '[[edg::r_ghost(void lem15(int n) { })]];\nvoid lem15(int n) { } // E:' + r'function\s+"lem15(\(.*\))?"\s+has\s+already\s+been\s+defined'),
 ('A ghost variable in a function pointer initializer of a call.', '[[edg::r_ghost(void lem16(int n) { })]];\nvoid g16(void (*p)(int)) { }\n' + f('f16') + ' {\n  g16(lem16); // E:' + NF('lem16') + '\n}'),
 ('The name used in an expression in a nested block.', f('f17', 'int x') + ' {\n  [[edg::r_ghost(int g17 = 0)]];\n  if (x) {\n    x = g17; // E:' + NV('g17') + '\n  }\n}'),
    ]
cxx = common(False) + [
 ('A lambda capture of a ghost local.', 'void f18() {\n  [[edg::r_ghost(int g18 = 0)]];\n  auto l = [g18] { return 1; }; (void)l; // E:' + NV('g18') + '\n}'),
 ('The body of a lambda.', 'void f19() {\n  [[edg::r_ghost(int g19 = 0)]];\n  auto l = [&] { return g19; }; (void)l; // E:' + NV('g19') + '\n}'),
 ('decltype of a ghost local.', 'void f20() {\n  [[edg::r_ghost(int g20 = 0)]];\n  decltype(g20) w = 0; (void)w; // E:' + NV('g20') + '\n}'),
 ('noexcept of a call of a lemma.', '[[edg::r_ghost(void lem21(int n) { })]];\nvoid f21() {\n  bool b = noexcept(lem21(1)); (void)b; // E:' + NF('lem21') + '\n}'),
 ('A template argument.', 'template <unsigned long N> struct X22 { };\nvoid f22() {\n  [[edg::r_ghost(int g22 = 0)]];\n  X22<sizeof(g22)> x; (void)x; // E:' + NV('g22') + '\n}'),
 ('A call of a lemma through a using-declaration.', '[[edg::r_ghost(void lem23(int n) { })]];\nvoid f23() {\n  using ::lem23;\n  lem23(1); // E:' + NF('lem23') + '\n}'),
 ('A call that argument-dependent lookup resolves to a lemma.', 'namespace N24 { struct T24 { }; }\n[[edg::r_ghost(void lem24(N24::T24 t) { })]];\nnamespace N24 { }\nvoid f24() {\n  N24::T24 t;\n  lem24(t); // E:' + NF('lem24') + '\n}'),
 ('A call in a function template (found when the template is instantiated).', '[[edg::r_ghost(void lem25(int n) { })]];\ntemplate <class T> void t25(T x) {\n  lem25(x); // E:' + NF('lem25') + '\n}\nvoid f25() { t25(1); }'),
 ('A member function body.', '[[edg::r_ghost(int gv26 = 1)]];\nstruct S26 {\n  int m() { return gv26; } // E:' + NV('gv26') + '\n};'),
 ('if constexpr.', 'void f27() {\n  [[edg::r_ghost(int g27 = 0)]];\n  if constexpr (sizeof(g27) == 4) { } // E:' + NV('g27') + '\n}'),
 ('A ghost local of a class type in sizeof.', 'struct S29 { };\nvoid f29() {\n  [[edg::r_ghost(S29 g29 = S29())]];\n  unsigned long z = sizeof(g29); (void)z; // E:' + NV('g29') + '\n}'),
]
cc = common(True) + [
 ('_Generic of a ghost local.', 'void f18(void) {\n  [[edg::r_ghost(int g18 = 0)]];\n  int y = _Generic(g18, int: 1, default: 2); (void)y; // E:' + NV('g18') + '\n}'),
 ('typeof of a ghost local.', 'void f19(void) {\n  [[edg::r_ghost(int g19 = 0)]];\n  typeof(g19) w = 0; (void)w; // E:' + NV('g19') + '\n}'),
 ('A ghost variable hides a typedef name in sizeof.', 'typedef int T20;\nvoid f20(void) {\n  [[edg::r_ghost(int T20 = 0)]];\n  unsigned long z = sizeof(T20); (void)z; // E:' + NV('T20') + '\n}'),
 ('__builtin_constant_p of a ghost local.', 'void f21(void) {\n  [[edg::r_ghost(int g21 = 0)]];\n  int y = __builtin_constant_p(g21); (void)y; // E:' + NV('g21') + '\n}'),
]
build('GH-spec-only-names', '.sft.cpp', '--c++20 --instantiate=used', cxx,
      '[GH #?] The name of a spec-only entity cannot be used in code',
      ['// The name of a function or variable that spec-only code declares can only be used in spec-only code and in the',
       '// arguments of registered attributes, in every context, the unevaluated and constant ones included (the check is',
       '// where the front end builds the expression, so the context does not matter).  A declaration in code of an',
       '// entity that is spec-only is an error.  Every case has its own diagnostic at its own line.'])
build('GH-spec-only-names-c', '.sft.c', '--c23', cc,
      '[GH #?] The name of a spec-only entity cannot be used in code in C',
      ['// The same as GH-spec-only-names in C23: _Generic, typeof, __builtin_constant_p, an enumerator and a typedef name',
       '// hidden by a spec-only variable.'])
# accepted
ok = [
 ('The names in spec-only code, and in registered attributes.', '[[edg::r_ghost(int gv1 = 3)]];\n[[edg::r_ghost(void lem1(int n) { int k = n + gv1; k = k; })]];\n[[edg::r_ghost(void lem2(int n) { lem1(n); })]];\nvoid f1(int a) [[edg::r_pre(a > gv1)]] {\n  [[edg::r_ghost(int g = a + gv1)]];\n  [[edg::r_ghost(lem2(g))]];\n  [[edg::r_ghost(g = g + 1)]];\n  [[edg::r_ghost(sizeof(g))]];\n  a = a + 1;\n}'),
 ('A name in the argument of a statement attribute and of a function attribute.', '[[edg::r_ghost(int gv2 = 3)]];\nint f2(int a) [[edg::r_pre(a > gv2), edg::r_post(r, r > gv2)]];\nint f2b(int a) [[edg::r_post(r, r > gv2)]] { return a; }\nvoid f2c(int a) {\n  [[edg::r_stmt(a > gv2)]] while (a > 0) { --a; }\n}'),
 ('A name in the arguments of the attributes of a function template and of a member of a class template, and their instances.', '[[edg::r_ghost(int gv4 = 3)]];\ntemplate <class T> int ft4(T x) [[edg::r_pre(x > gv4), edg::r_post(r, r > gv4)]] { return x; }\ntemplate <class T> struct C4 { int m(T x) [[edg::r_pre(x > gv4)]]; };\ntemplate <class T> int C4<T>::m(T x) [[edg::r_pre(x > gv4)]] { return x; }\nint use4() {\n  C4<int> c;\n  return ft4(1) + c.m(2);\n}'),
 ('An ordinary variable and function with the same name in another scope.', '[[edg::r_ghost(int gv3 = 3)]];\nstruct S3 { int gv3; };\nvoid f3(S3 s) { int x = s.gv3; (void)x; }\nnamespace N3 { int gv3 = 1; void use() { gv3 = 2; } }'),
]
build('GH-spec-only-names-ok', '.sft.cpp', '--c++20 --instantiate=used', ok,
      '[GH #?] The names of spec-only entities in spec-only code and in the arguments of registered attributes',
      ['// What is accepted: a name in spec-only code (a lemma that calls an earlier one, a ghost local that is read and',
       '// written, a sizeof) and in the arguments of registered attributes (the test attributes edg::r_pre, edg::r_post',
       '// and edg::r_stmt); and an ordinary entity with the same name in another scope.'])
