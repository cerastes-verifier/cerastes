import pathlib
P=pathlib.Path(__file__).parent/'p'
for f in P.glob('*'): f.unlink()
B=pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/internal/pending/s14/planning/programs/b1_count.c').read_text()
INV='  CERASTES_INVARIANT(nodes(n) && 0 <= i'
K='CERASTES_KEEPS(nodes_count(n) <= INT_MAX - i, cerastes_whole(nodes_count(n)) == i + nodes_count(n))'
def w(name,txt,ext='c'): (P/f'{name}.{ext}').write_text(txt)
def walk(name,k,pre='',decl='',where='before',ext='c',body=None):
    t=B.replace('#include <stdlib.h>\n','#include <stdlib.h>\n'+pre)
    if where=='before': t=t.replace(INV,decl+'  '+k+'\n'+INV)
    if where=='after': t=t.replace('  while (n != NULL) {',decl+'  '+k+'\n  while (n != NULL) {')
    w(name,t,ext)
w('w_base_noclause',B)
walk('w_r1',K); walk('w_empty','CERASTES_KEEPS()'); walk('w_after',K,where='after')
walk('w_raw','[[cerastes::keeps(true, true)]]'); walk('w_raw_empty','[[cerastes::keeps()]]'); walk('w_raw_bare','[[cerastes::keeps]]')
walk('w_one','CERASTES_KEEPS(true)'); walk('w_three','CERASTES_KEEPS(true, true, true)')
walk('w_using','[[using cerastes: keeps(true, true)]]',ext='cpp'); walk('w_list','[[cerastes::invariant(true), cerastes::keeps(true, true)]]')
walk('w_miss','[[cerastes::keep(true, true)]]'); walk('w_miss2','[[cerastes::Keeps(true, true)]]'); walk('w_otherns','[[other::keeps(true, true)]]'); walk('w_nons','[[keeps(true, true)]]')
walk('w_uu','[[__cerastes__::keeps(true, true)]]'); walk('w_uu2','[[cerastes::__keeps__(true, true)]]')
walk('w_gnu','__attribute__((keeps(true, true)))'); walk('w_gnu2','__attribute__((cerastes::keeps(true, true)))')
# grammar
G={
 'strlen':'CERASTES_KEEPS(cerastes_strlen(s2) < 5, true)',
 'strlen_lit':'CERASTES_KEEPS(cerastes_strlen("abc") < 5, true)',
 'old_x':'CERASTES_KEEPS(cerastes_old(s) == s, true)',
 'old_mem':'CERASTES_KEEPS(cerastes_old(s->head) == NULL, true)',
 'old_star':'CERASTES_KEEPS(cerastes_old(*q) == 0, true)',
 'cursor_null':'CERASTES_KEEPS(n != NULL, true)',
 'cursor_cmp':'CERASTES_KEEPS(n == head, true)',
 'cursor_then':'CERASTES_KEEPS(true, n == head)',
 'cursor_int':'CERASTES_KEEPS(n, true)',
 'whole_only':'CERASTES_KEEPS(true, cerastes_whole(nodes_count(n)) >= 0)',
 'whole_cast':'CERASTES_KEEPS(true, (long)cerastes_whole(nodes_count(n)) >= 0)',
 'whole_nested':'CERASTES_KEEPS(true, cerastes_whole(cerastes_whole(nodes_count(n))) >= 0)',
 'whole_arith':'CERASTES_KEEPS(true, cerastes_whole(nodes_count(n) + 1) >= 0)',
 'whole_castin':'CERASTES_KEEPS(true, cerastes_whole((long)nodes_count(n)) >= 0)',
 'whole_paren':'CERASTES_KEEPS(true, cerastes_whole((nodes_count(n))) >= 0)',
 'whole_comma':'CERASTES_KEEPS(true, cerastes_whole((0, nodes_count(n))) >= 0)',
 'whole_fn':'CERASTES_KEEPS(true, *(int*)cerastes_whole_(nodes_count(n)) >= 0)',
 'whole_fn_other':'CERASTES_KEEPS(true, *(long*)cerastes_whole_(nodes_count(n)) >= 0)',
 'whole_fn_short':'CERASTES_KEEPS(true, *(const short*)cerastes_whole_(nodes_count(n)) >= 0)',
 'whole_fn_uns':'CERASTES_KEEPS(true, *(const unsigned*)cerastes_whole_(nodes_count(n)) >= 0)',
 'whole_fn_ptr':'CERASTES_KEEPS(true, cerastes_whole_(nodes_count(n)) != NULL)',
 'whole_fn_two':'CERASTES_KEEPS(true, *(int*)cerastes_whole_(nodes_count(n), 1) >= 0)',
 'whole_fn_none':'CERASTES_KEEPS(true, *(int*)cerastes_whole_() >= 0)',
 'whole_idx':'CERASTES_KEEPS(true, ((int*)cerastes_whole_(nodes_count(n)))[0] >= 0)',
 'whole_in_old':'CERASTES_KEEPS(true, cerastes_old(cerastes_whole(nodes_count(n))) >= 0)',
 'whole_sizeof':'CERASTES_KEEPS(true, sizeof(cerastes_whole(nodes_count(n))) == 4)',
 'whole_when_sizeof':'CERASTES_KEEPS(sizeof(cerastes_whole(nodes_count(n))) == 4, true)',
 'whole_oldval':'CERASTES_KEEPS(true, cerastes_whole(cerastes_old_value(stack_count(s))) >= 0)',
 'and':'CERASTES_KEEPS(i >= 0 && nodes_count(n) < 7, i >= 0 || cerastes_whole(nodes_count(n)) > 3)',
 'div':'CERASTES_KEEPS(i != 0 && 100 / i > nodes_count(n), true)',
 'div_g':'CERASTES_KEEPS(100 / nodes_count(n) > i, true)',
 'shift_g':'CERASTES_KEEPS((1 << nodes_count(n)) > i, true)',
 'assign':'CERASTES_KEEPS((i = 1) == 1, true)',
 'comma':'CERASTES_KEEPS((0, nodes_count(n)) >= 0, true)',
 'comma2':'CERASTES_KEEPS((i, true), true)',
 'inst':'CERASTES_KEEPS(nodes(n), true)',
 'owns':'CERASTES_KEEPS(cerastes_owns(n->value), true)',
 'ownsblk':'CERASTES_KEEPS(n == NULL || cerastes_owns_block(n), true)',
 'unf':'CERASTES_KEEPS(cerastes_unfolding(nodes(n), n == NULL ? true : n->value > 0), true)',
 'cond_ptr':'CERASTES_KEEPS((nodes_count(n) > 0 ? n : head) != NULL, true)',
 'cond':'CERASTES_KEEPS(i > 0 ? nodes_count(n) > 0 : true, true)',
 'dbl':'CERASTES_KEEPS(1.0 < 2.0, true)',
 'dbl2':'CERASTES_KEEPS((double)i < 2.0, true)',
 'dblg':'CERASTES_KEEPS((double)nodes_count(n) < 2.0, true)',
 'str':'CERASTES_KEEPS("abc", true)',
 'sizeof':'CERASTES_KEEPS(sizeof(*n) > 0, true)',
 'enumc':'CERASTES_KEEPS(E1 > 0, true)',
 'constg':'CERASTES_KEEPS(cg > 0, true)',
 'vol':'CERASTES_KEEPS(vi > 0, true)',
 'statl':'CERASTES_KEEPS(si > 0, true)',
 'structl':'CERASTES_KEEPS(loc.value > 0, true)',
 'arrl':'CERASTES_KEEPS(arr[0] > 0, true)',
 'uninitl':'CERASTES_KEEPS(un > 0, true)',
 'ghost':'CERASTES_KEEPS(gh > 0, true)',
 'seqgh':'CERASTES_KEEPS(cerastes_seq_len(gs) >= 0, true)',
 'seqat':'CERASTES_KEEPS(cerastes_seq_at(gs, 0) >= 0, true)',
 'uninstat':'CERASTES_KEEPS(__builtin_constant_p(i), true)',
 'stmtexpr':'CERASTES_KEEPS(({ true; }), true)',
 'fnptr':'CERASTES_KEEPS(nodes_count == nodes_count, true)',
 'neg':'CERASTES_KEEPS(!nodes_count(n), true)',
 'measure':'CERASTES_KEEPS(nodes_count(n) - nodes_count(n) == 0, true)',
 'false':'CERASTES_KEEPS(false, true)',
 'thenfalse':'CERASTES_KEEPS(true, false)',
 'intconst':'CERASTES_KEEPS(1, 1)',
 'null':'CERASTES_KEEPS(NULL, true)',
 'nullptr':'CERASTES_KEEPS(nullptr, true)',
 'emptyfirst':'CERASTES_KEEPS(, true)',
 'emptysecond':'CERASTES_KEEPS(true, )',
 'emptyboth':'CERASTES_KEEPS(,)',
 'pack':'CERASTES_KEEPS((true, true))',
 'named':'CERASTES_KEEPS(r, true)',
 'string':'CERASTES_KEEPS("a", "b")',
}
PRE='enum { E1 = 1 };\nconst int cg = 3;\n'
D='  volatile int vi = 1; static int si = 1; struct node loc = {0, 0}; int arr[2] = {1, 2}; int un; const char *s2 = "ab"; int qq = 0; int *q = &qq; CERASTES_GHOST(int gh = 1;)\n'
for n,k in G.items(): walk('g_'+n,k,pre=PRE,decl='')
for n in ['vol','statl','structl','arrl','uninitl','ghost','strlen','old_star']:
    d={'vol':'volatile int vi = 1;','statl':'static int si = 1;','structl':'struct node loc = {0, 0};','arrl':'int arr[2] = {1, 2};','uninitl':'int un;','ghost':'CERASTES_GHOST(int gh = 1;)','strlen':'const char *s2 = "ab";','old_star':'int qq = 0; int *q = &qq;'}[n]
    walk('g_'+n,G[n],pre=PRE,decl='  '+d+'\n')
for n in ['seqgh','seqat']:
    walk('g_'+n,G[n],pre=PRE,decl='  CERASTES_GHOST(cerastes_seq(int) gs = cerastes_seq_empty(int);)\n')
