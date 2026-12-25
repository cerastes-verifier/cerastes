import pathlib
A=pathlib.Path(__file__).parent; P=A/'p'
B=pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/internal/pending/s14/planning/programs/b1_count.c').read_text()
pre=B[:B.index('CERASTES_PREDICATE bool stack(')]
def loc(n,k,par,req,extra='',inv=''):
    t=pre+f'''int walkl({par})
    CERASTES_REQUIRES({req})
    CERASTES_ENSURES(r, {req} && r >= 0)
{{
  struct node *n = NULL;
  CERASTES_FOLD(nodes(n));
  {extra}
  int i = 0;
  CERASTES_INVARIANT(nodes(n) && 0 <= i && i <= INT_MAX - nodes_count(n){inv})
  CERASTES_DECREASES(nodes_count(n))
  {k}
  while (n != NULL) {{
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
    i++;
  }}
  return i;
}}
'''
    for e in ('c','cpp'): (P/f'{n}.{e}').write_text(t)
loc('l_ctl','','const char *t','cerastes_string(t)')
loc('l_strlen','CERASTES_KEEPS(cerastes_strlen(t) < 5, true)','const char *t','cerastes_string(t)')
loc('l_strlen_then','CERASTES_KEEPS(true, cerastes_whole(nodes_count(n)) >= 0 && cerastes_strlen(t) < 5)','const char *t','cerastes_string(t)')
loc('l_strlen_g','CERASTES_KEEPS(nodes_count(n) + cerastes_strlen(t) < 5, true)','const char *t','cerastes_string(t)')
loc('l_deref','CERASTES_KEEPS(*q == 0, true)','int *q','cerastes_owns(*q)')
loc('l_deref_and','CERASTES_KEEPS(i > 0 && *q == 0, true)','int *q','cerastes_owns(*q)')
loc('l_idx','CERASTES_KEEPS(q[0] == 0, true)','int *q','cerastes_owns(*q)')
loc('l_olddr','CERASTES_KEEPS(cerastes_old(*q) == 0, true)','int *q','cerastes_owns(*q)')
loc('l_oldvdr','CERASTES_KEEPS(cerastes_old_value(*q) == 0, true)','int *q','cerastes_owns(*q)')
loc('l_ptrlt_inv','','int *q, int *q2','q == q2',inv=' && q <= q2')
loc('l_ptreq_inv','','int *q, int *q2','q == q2',inv=' && q == q2')
loc('l_uninit_inv','','int *q, int *q2','q == q2',extra='int un;',inv=' && un == un')
loc('l_uninit_k','CERASTES_KEEPS(un > 0, true)','int *q, int *q2','q == q2',extra='int un;')
loc('l_atominv_k','CERASTES_KEEPS()','int *q','cerastes_owns(*q)',inv=' && *q == 0')
