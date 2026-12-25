import pathlib
A=pathlib.Path(__file__).parent; P=A/'p'
H='#include <cerastes.h>\n'
OK='int ok(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return x;\n}\n'
def both(n,t):
    for e in ('c','cpp'): (P/f'{n}.{e}').write_text(t)
C={'typeof':'__typeof__(cerastes_old_value(x)) z = x; y = z;','alignof':'y = (int)_Alignof(__typeof__(cerastes_old_value(x)));'}
for n,s in C.items(): both('o_'+n,H+'int f(int x)\n{\n  int y = x;\n  %s\n  return y;\n}\n'%s)
both('o_pred',H+'CERASTES_PREDICATE bool P(int *p)\n{\n  return cerastes_owns(*p) && cerastes_old_value(*p) == 0;\n}\n'+OK)
both('o_unread_decl',H+'int f(int x)\n    CERASTES_REQUIRES(cerastes_old_value(x) == x);\n'+OK)
both('o_pure_unused',H+'CERASTES_PURE int f(int x)\n{\n  return cerastes_old_value(x);\n}\n'+OK)
