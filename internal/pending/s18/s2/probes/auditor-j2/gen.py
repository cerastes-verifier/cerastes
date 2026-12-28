# one function per position: where a quantified member read and a conditional chain read can share a statement, a loop or a function
import sys
P=sys.argv[1]
pre='#include "../mk.h"\n'
F='''int f(int have, int k, struct P *p, int m)
    CERASTES_REQUIRES(cerastes_owns_range(p, m) && 0 <= m && cerastes_forall(x_zero, p, m))
    CERASTES_ENSURES(r, cerastes_owns_range(p, m))
{
  MAKE;
  int v = 0;
%s
  STEP;
  DROP;
  return v;
}
'''
C='(!have || n->next->value == 5)'
Q='cerastes_forall(x_zero, p, m)'
L='''  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && %s)
  CERASTES_DECREASES(m - i)
  while (i < m) {
%s
    i = i + 1;
  }
'''
pos={
 'chk_cq': f'  CERASTES_CHECK({C} && {Q});',
 'chk_qc': f'  CERASTES_CHECK({Q} && {C});',
 'chk_flag_q_c': f'  CERASTES_CHECK((have || !have) && {Q} && {C});',
 'chk_or': f'  CERASTES_CHECK(!have || ({Q} && n->next->value == 5));',
 'chk_cond': f'  CERASTES_CHECK(have ? n->next->value == 5 && {Q} : {Q});',
 'chk_not': f'  CERASTES_CHECK(!(have && !{Q}));',
 'chk_arg_chain': '  CERASTES_CHECK(cerastes_forall(x_or, p, m, have ? n->next->value : 0));',
 'chk_len_chain': '  if (have) { n->next->value = 0; CERASTES_CHECK(cerastes_forall(x_zero, p, n->next->value)); }',
 'inv_chain': '  if (!have) { n->next = NULL; }\n'+L%(Q+' && (!have || n->next->value == 5)','    p[i].x = 0;'),
 'inv_only_q_body_chain': L%(Q,'    v = have && n->next->value > 0;'),
 'inv_only_q_body_check': L%(Q,f'    CERASTES_CHECK({C} && {Q});'),
 'inv_only_q_body_fold': L%(Q,'    STEP;'),
 'inv_reads_atom': L%(Q+' && cerastes_reads(n->value)','    v = n->value;'),
 'cond_chain': '''  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && %s)
  CERASTES_DECREASES(m - i)
  while (i < m && (!have || n->next->value == 5)) {
    i = i + 1;
  }
'''%Q,
 'step_chain': '''  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && %s)
  CERASTES_DECREASES(m - i)
  for (; i < m; v = have && n->next->value > 0) {
    i = i + 1;
  }
'''%Q,
 'dowhile0': f'  do {{ v = have && n->next->value > 0; CERASTES_CHECK({C} && {Q}); }} while (0);',
 'sw_case': f'  switch (k) {{\n  case 1:\n    CERASTES_CHECK({C} && {Q});\n    break;\n  default:\n    v = have && n->next->value > 0;\n  }}',
 'sw_head': f'  switch ((int)(have && n->next->value > 0)) {{\n  case 1:\n    CERASTES_CHECK({Q});\n  }}',
 'stmt_after_loop': L%(Q,'    p[i].x = 0; have = 0;')+f'  CERASTES_CHECK({C} && {Q});\n  have = 0;',
 'comma': '  v = (have = 0, have && n->next->value > 0);\n  CERASTES_CHECK(%s);'%Q,
 'keeps': '''  if (!have) { n->next = NULL; }
  struct node *w = n;
  CERASTES_KEEPS(n)
  while (w != NULL) { w = w->next; }
  CERASTES_CHECK(%s);'''%Q,
}
for k,b in pos.items():
    open(f'{P}/{k}.c','w').write(pre+F%b)
