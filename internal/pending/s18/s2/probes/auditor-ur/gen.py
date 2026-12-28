import sys
P='''#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int sink(int x) { return x; }
#define PAIR(x) CERASTES_FOLD(cerastes_owns_block(x)); CERASTES_UNFOLD(cerastes_owns_block(x));
'''
H='''int %s(struct node *n, int have, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  int v = 0;
'''
R='  v = have && n->next != NULL && n->next->value > 0;\n'
F='CERASTES_UNFOLD(cerastes_owns_block(n)); CERASTES_FOLD(cerastes_owns_block(n));'
fs=[]
def f(name,body): fs.append((name,body))
f('w_then','  if (k) { %s }\n'%F+R+'  return v;\n')
f('w_else','  if (k) { v = 1; } else { %s }\n'%F+R+'  return v;\n')
f('w_elif','  if (k) { v = 1; } else if (k == 3) { v = 2; } else { { %s } }\n'%F+R+'  return v;\n')
f('w_block','  { { %s } }\n'%F+R+'  return v;\n')
f('w_loop','  int i = 0;\n  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)\n  CERASTES_INVARIANT(0 <= i && i <= 3)\n  while (i < 3) { %s i = i + 1; }\n'%F+R+'  return v;\n')
f('w_for','  int i = 0;\n  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)\n  CERASTES_INVARIANT(0 <= i && i <= 3)\n  for (i = 0; i < 3; i = i + 1) { %s }\n'%F+R+'  return v;\n')
f('w_once','  do { %s } while (0);\n'%F+R+'  return v;\n')
f('w_switch','  switch (k) { case 1: %s break; default: break; }\n'%F+R+'  return v;\n')
f('w_switch2','  switch (k) { case 1: { %s } break; default: v = 1; }\n'%F+R+'  return v;\n')
f('w_nested_switch','  switch (k) { case 1: switch (have) { case 2: %s break; default: break; } break; default: break; }\n'%F+R+'  return v;\n')
f('w_after_return',R+'  return v;\n  %s\n  return v;\n'%F)
f('w_goto',R+'  if (k) { goto out; }\n  %s\nout:\n  return v;\n'%F)
f('w_goto_dead',R+'  goto out;\n  %s\nout:\n  return v;\n'%F)
f('w_label',R+'  if (k) { goto out; }\nout:\n  %s\n  return v;\n'%F)
f('w_macro',R+'  if (n->value > 0) { PAIR(n) }\n  return v;\n')
f('w_behind',R+'  %s\n  return v;\n'%F.replace('CERASTES_UNFOLD(cerastes_owns_block(n)); ',''))
f('w_fold_only','  v = n->value;\n  CERASTES_FOLD(cerastes_owns_block(n));\n'+R+'  return v;\n')
f('w_unfold_only','  CERASTES_UNFOLD(cerastes_owns_block(n));\n'+R+'  return v;\n')
f('w_if_no_brace','  if (k)\n    CERASTES_UNFOLD(cerastes_owns_block(n));\n'+R+'  return v;\n')
f('w_dead_if','  if (0) { %s }\n'%F+R+'  return v;\n')
f('w_dead_switch','  switch (k) { default: break; %s }\n'%F+R+'  return v;\n')
f('n_none',R+'  return v;\n')
f('n_none_sw','  switch (have && n->next != NULL && n->next->value > 0) { case 1: v = 1; break; default: break; }\n  return v;\n')
f('n_none_if','  if (have && n->next != NULL && n->next->value > 0) { have = 0; v = 1; }\n  return v;\n')
f('w_sw_head','  %s\n  switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; v = 1; break; default: break; }\n  return v;\n'%F)
f('w_sw_in_sw','  %s\n  switch (k) { case 1: switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; v = 1; break; default: break; } break; case 2: case 3: v = have && n->next != NULL && n->next->value > 0; case 4: if (have && n->next != NULL && n->next->value > 0) { have = 0; } break; default: v = have ? (n->next != NULL ? n->next->value : 0) : 0; }\n  return v;\n'%F)
f('w_sw_in_sw_first','  %s\n  switch (k) { case 1: case 2: case 3: switch ((have && n->next != NULL) ? n->next->value : 0) { case 1: k = 0; break; case 0: v = 1; } k = 4; }\n  return v;\n'%F)
f('w_sw_decl','  %s\n  switch (k) { int t; case 1: t = have && n->next != NULL && n->next->value > 0; v = t; v = t && n->next != NULL && n->next->value > 3; break; default: { int u = 1; int w = u && n->next != NULL && n->next->value > 0; v = w; } }\n  return v;\n'%F)
f('w_sw_loop','  %s\n  int i = 0;\n  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && n != NULL)\n  CERASTES_INVARIANT(0 <= i && i <= 3)\n  while (i < 3) { switch (k) { case 1: switch (have && n->next != NULL && n->next->value > 0) { case 1: have = 0; break; default: break; } break; case 2: i = i + 1; continue; default: v = have && n->next != NULL && n->next->value > 0; } i = i + 1; }\n  return v;\n'%F)
f('w_sw_return','  %s\n  switch (k) { case 1: return have && n->next != NULL && n->next->value > 0; case 2: sink(have && n->next != NULL && n->next->value > 0); break; default: CERASTES_CHECK(!(have && n->next != NULL) || n->next->value > -2147483647 - 1 || true); }\n  return v;\n'%F)
f('w_sw_goto','  %s\n  switch (k) { case 1: if (have && n->next != NULL && n->next->value > 0) goto done; break; default: v = 3; }\ndone:\n  v = v + (have && n->next != NULL && n->next->value > 0);\n  return v;\n'%F)
base=sys.argv[1]
# each function in a file of its own, and pairs of (with, without) in one file
for name,b in fs:
    open(f'{base}/{name}.c','w').write(P+H%name+b+'}\n')
allp=P
for name,b in fs:
    allp+=H%name+b+'}\n'
    allp+=H%('z_'+name)+R+'  return v;\n}\n'
open(f'{base}/all.c','w').write(allp)
