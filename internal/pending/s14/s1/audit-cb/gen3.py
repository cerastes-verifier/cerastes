import pathlib
A=pathlib.Path(__file__).parent; P=A/'p'
B=pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/internal/pending/s14/planning/programs/b1_count.c').read_text()
INV='  CERASTES_INVARIANT(nodes(n) && 0 <= i'
H='#include <cerastes.h>\n'
def w(n,t,ext): (P/f'{n}.{ext}').write_text(t)
def both(n,t):
    w(n,t,'c'); w(n,t,'cpp')
OK='int ok(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return x;\n}\n'
L='  int i = 0;\n  CERASTES_INVARIANT(0 <= i && i <= 5)\n  CERASTES_DECREASES(5 - i)\n  %s\n  while (i < 5) { i++; }\n'
# x_: names
both('x_fn_keeps',H+'int keeps(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return x;\n}\nint f(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return keeps(x);\n}\n')
both('x_var_keeps',H+'int f(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  int keeps = x;\n  return keeps;\n}\n')
both('x_member_keeps',H+'struct S { int keeps; };\nint f(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  struct S s;\n  s.keeps = x;\n  return s.keeps;\n}\n')
both('x_macro_keeps_obj',H+'#define keeps 1\n'+OK)
both('x_macro_keeps_fn',H+'#define keeps(x) (x)\n'+OK)
both('x_macro_keeps_nohdr','#define keeps(x) (x)\nint f(int x)\n{\n  return keeps(x);\n}\n')
both('x_macro_keeps_undef','#define keeps 1\n#undef keeps\n'+H+OK)
both('x_fn_whole',H+'int whole(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return x;\n}\n')
both('x_fn_cwhole_before','int cerastes_whole(int x);\n'+H+OK)
both('x_fn_cwhole_after',H+'int cerastes_whole(int x);\n'+OK)
both('x_fn_cwhole_nohdr','int cerastes_whole(int x)\n{\n  return x;\n}\nint f(int x)\n{\n  return cerastes_whole(x);\n}\n')
both('x_fn_cwhole__nohdr','int cerastes_whole_(int x)\n{\n  return x;\n}\nint f(int x)\n{\n  return cerastes_whole_(x);\n}\n')
both('x_fn_cwhole__decl_nohdr','const void *cerastes_whole_(int x);\nint f(int x)\n{\n  return *(const int *)cerastes_whole_(x);\n}\n')
both('x_mac_undef',H+'#undef CERASTES_KEEPS\n#define CERASTES_KEEPS(...)\n'+OK)
both('x_mac_undefonly',H+'#undef CERASTES_KEEPS\n'+OK)
both('x_mac_whole',H+'#undef cerastes_whole\n#define cerastes_whole(e) (e)\n'+OK)
both('x_mac_before','#define CERASTES_KEEPS(...)\n'+H+OK)
both('x_mac_nohdr','#define CERASTES_KEEPS(...)\nint f(int n)\n{\n  int i = 0;\n  [[cerastes::invariant(0 <= i && i <= 5)]] [[cerastes::decreases(5 - i)]] CERASTES_KEEPS()\n  while (i < 5) { i++; }\n  return i;\n}\n')
both('x_push',H+'#pragma push_macro("CERASTES_KEEPS")\n#undef CERASTES_KEEPS\n#define CERASTES_KEEPS(...)\n'+OK)
# user macros that wrap the clause
both('x_wrap',H+'#define MYK(...) CERASTES_KEEPS(__VA_ARGS__)\nint f(void)\n{\n'+L%'MYK()'+'  return i;\n}\n')
both('x_wrap2',H+'#define MYK CERASTES_KEEPS\nint f(void)\n{\n'+L%'MYK()'+'  return i;\n}\n')
both('x_token',H+'#define J(a,b) a##b\nint f(void)\n{\n'+L%'[[cerastes::J(ke,eps)()]]'+'  return i;\n}\n')
# whole in code
C={'code':'y = cerastes_whole(x);','codefn':'(void)cerastes_whole_(x);','sizeof':'y = (int)sizeof(cerastes_whole(x));','typeof':'__typeof__(cerastes_whole(x)) z = x; y = z;','addr':'const void *p = &cerastes_whole(x); (void)p;','fnaddr':'const void *(*p)(...) = cerastes_whole_; (void)p;','assign':'cerastes_whole(x) = 3;','check':'CERASTES_CHECK(cerastes_whole(x) == x);','checkraw':'CERASTES_CHECK(cerastes_whole_(x) != 0);','cond':'if (cerastes_whole(x)) { }','case':'switch (x) { case cerastes_whole(1): break; default: break; }','ghost':'CERASTES_GHOST(int g = cerastes_whole(x);)','alignof':'y = (int)_Alignof(__typeof__(cerastes_whole(x)));','staticassert':'static_assert(sizeof(cerastes_whole(x)) == 4, "");','comma':'y = (cerastes_whole(x), x);','ghostp':'CERASTES_GHOST(int g = 0;) CERASTES_GHOST(g = cerastes_whole(x);)','inv':'int k = 0; CERASTES_INVARIANT(cerastes_whole(x) == x) CERASTES_DECREASES(5 - k) while (k < 5) { k++; }','dec':'int k = 0; CERASTES_INVARIANT(k <= 5) CERASTES_DECREASES(cerastes_whole(5 - k)) while (k < 5) { k++; }'}
for n,s in C.items(): both('y_'+n,H+'int f(int x)\n{\n  int y = x;\n  %s\n  return y;\n}\n'%s)
both('y_requires',H+'int f(int x)\n    CERASTES_REQUIRES(cerastes_whole(x) == x)\n{\n  return x;\n}\n')
both('y_ensures',H+'int f(int x)\n    CERASTES_ENSURES(r, r == cerastes_whole(x))\n{\n  return x;\n}\n')
both('y_ensures_old',H+'int f(int x)\n    CERASTES_ENSURES(r, r == cerastes_old(cerastes_whole(x)))\n{\n  return x;\n}\n')
both('y_fdec',H+'int f(int x)\n    CERASTES_REQUIRES(x >= 0)\n    CERASTES_DECREASES(cerastes_whole(x))\n{\n  return x > 0 ? f(x - 1) : 0;\n}\n')
both('y_pure_unused',H+'CERASTES_PURE int f(int x)\n{\n  return cerastes_whole(x);\n}\n'+OK)
both('y_pure_used',H+'CERASTES_PURE int f(int x)\n{\n  return cerastes_whole(x);\n}\nint h(int x)\n    CERASTES_ENSURES(r, r == f(x))\n{\n  return x;\n}\n')
both('y_pure_called',H+'CERASTES_PURE int f(int x)\n{\n  return cerastes_whole(x);\n}\nint h(int x)\n{\n  return f(x);\n}\n')
both('y_pure_contract',H+'CERASTES_PURE int f(int x)\n    CERASTES_ENSURES(r, r == x)\n{\n  return cerastes_whole(x);\n}\n'+OK)
both('y_pred',H+'CERASTES_PREDICATE bool P(int *p)\n{\n  return cerastes_owns(*p) && cerastes_whole(*p) == 0;\n}\n'+OK)
both('y_unread_decl',H+'int f(int x)\n    CERASTES_REQUIRES(cerastes_whole(x) == x);\n'+OK)
both('y_global',H+'int g = sizeof(cerastes_whole(1));\n'+OK)
both('y_array',H+'int g[sizeof(cerastes_whole(1))];\n'+OK)
# loop in pure
for t,k in (('','CERASTES_KEEPS()'),('_ctl','')):
    lp=L%k
    both('z_pure_used'+t,H+'CERASTES_PURE int h(void)\n{\n%s  return i;\n}\nint g(void)\n    CERASTES_ENSURES(r, r == h())\n{\n  return 5;\n}\n'%lp)
    both('z_pure_called'+t,H+'CERASTES_PURE int h(void)\n{\n%s  return i;\n}\nint g(void)\n{\n  return h();\n}\n'%lp)
    both('z_pure_contract'+t,H+'CERASTES_PURE int h(void)\n    CERASTES_ENSURES(r, r == 5)\n{\n%s  return i;\n}\n'%lp+OK)
    both('z_ghost'+t,H+'int h(void)\n{\n  CERASTES_GHOST(int i = 0;)\n  CERASTES_GHOST(CERASTES_INVARIANT(0 <= i && i <= 5) CERASTES_DECREASES(5 - i) %s while (i < 5) { i = i + 1; })\n  return 0;\n}\n'%k+OK)
    both('z_lemma'+t,H+'CERASTES_LEMMA(\nvoid h(int n)\n    CERASTES_REQUIRES(n >= 0)\n    CERASTES_ENSURES(n >= 0)\n{\n  int i = 0; CERASTES_INVARIANT(0 <= i && i <= 5) CERASTES_DECREASES(5 - i) %s while (i < 5) { i = i + 1; }\n})\n'%k+OK)
# invariants wrapped in macros
def walk(n,k,inv=None,pre='',decl=''):
    t=B.replace('#include <stdlib.h>\n','#include <stdlib.h>\n'+pre)
    if inv: t=t.replace('CERASTES_INVARIANT(nodes(n) && 0 <= i',inv)
    both(n,t.replace('  CERASTES_DECREASES(nodes_count(n))\n  while',decl+'  '+k+'\n  CERASTES_DECREASES(nodes_count(n))\n  while').replace('struct node *head = s->head;','struct node *head = s->head; struct node *m = NULL; CERASTES_FOLD(nodes(m));'))
walk('v_mac_two','CERASTES_KEEPS()',inv='CERASTES_INVARIANT(nodes(n) && M && 0 <= i',pre='#define M nodes(m)\n')
walk('v_mac_two2','CERASTES_KEEPS()',inv='CERASTES_INVARIANT(M(n) && 0 <= i',pre='#define M(n) (nodes(n) && nodes(m))\n')
walk('v_mac_one','CERASTES_KEEPS()',inv='CERASTES_INVARIANT(M(n) && 0 <= i',pre='#define M(n) nodes(n)\n')
walk('v_two_clauses','CERASTES_KEEPS()',inv='CERASTES_INVARIANT(nodes(m)) CERASTES_INVARIANT(nodes(n) && 0 <= i')
walk('v_ctl','',inv='CERASTES_INVARIANT(M(n) && 0 <= i',pre='#define M(n) (nodes(n) && nodes(m))\n')
