import pathlib
A=pathlib.Path(__file__).parent; P=A/'p'
B=pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/internal/pending/s14/planning/programs/b1_count.c').read_text()
INV='  CERASTES_INVARIANT(nodes(n) && 0 <= i'
def both(n,t):
    for e in ('c','cpp'): (P/f'{n}.{e}').write_text(t)
def g(n,when,then,getter='',code=''):
    t=B.replace('CERASTES_PREDICATE bool stack(',getter+'\nCERASTES_PREDICATE bool stack(',1).replace(INV,code+f'  CERASTES_KEEPS({when}, {then})\n'+INV if when else code+INV)
    both('t_'+n,t)
def G(ty,ex,ens=''): return f'CERASTES_PURE {ty} gg(struct node *n)\n    CERASTES_REQUIRES(nodes(n))\n    CERASTES_DECREASES(nodes(n))\n{{\n  return cerastes_unfolding(nodes(n), {ex});\n}}\n'
for n,ty,ex,use in (('bool','bool','n == NULL ? true : gg(n->next)','gg(n)'),('short','short','n == NULL ? (short)0 : gg(n->next)','gg(n) == 0'),('uchar','unsigned char','n == NULL ? (unsigned char)0 : gg(n->next)','gg(n) == 0'),('ulong','unsigned long','n == NULL ? 0UL : gg(n->next)','gg(n) == 0'),('i128','__int128','n == NULL ? (__int128)0 : gg(n->next)','gg(n) == 0'),('enum','enum EE','n == NULL ? EA : gg(n->next)','gg(n) == EA'),('ptr','struct node *','n','gg(n) == NULL'),('seq','cerastes_seq(int)','n == NULL ? cerastes_seq_empty(int) : gg(n->next)','cerastes_seq_len(gg(n)) == 0')):
    pre='enum EE { EA, EB };\n' if n=='enum' else ''
    g(n+'_when',use,'true',pre+G(ty,ex)); g(n+'_whole','true',use.replace('gg(n)','cerastes_whole(gg(n))'),pre+G(ty,ex))
g('seqeq','true','cerastes_whole(gg(n)) == cerastes_seq_concat(gg(n), gg(n))',G('cerastes_seq(int)','n == NULL ? cerastes_seq_empty(int) : gg(n->next)'))
g('argcast','nodes_count((struct node *)n) >= 0','true'); g('argparen','nodes_count((n)) >= 0','true'); g('argaddr','nodes_count(&*n) >= 0','true'); g('argcond','nodes_count(i ? n : n) >= 0','true'); g('arghead','nodes_count(n == head ? n : n) >= 0','true')
g('code_typeof','','',code='  __typeof__(cerastes_whole(nodes_count(n))) zz = 0; (void)zz;\n')
g('code_typeof_plain','','',code='  __typeof__(nodes_count(n)) zz = 0; (void)zz;\n')
g('code_typeof_old','','',code='  __typeof__(cerastes_old_value(nodes_count(n))) zz = 0; (void)zz;\n')
g('typeof_in_clause','(__typeof__(cerastes_whole(nodes_count(n))))1 > 0','true')
g('userwhole_impure','true','cerastes_whole(imp(n)) >= 0','int imp(struct node *n);\n')
g('userwhole_pure','true','cerastes_whole(pp(i)) >= 0','CERASTES_PURE int pp(int x)\n{\n  return x;\n}\n')
g('userwhole_pred','true','cerastes_whole(nodes(n))')
