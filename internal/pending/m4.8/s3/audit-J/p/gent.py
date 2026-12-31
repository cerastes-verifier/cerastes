import sys
P=sys.argv[1]
exec(open(P+'/gens.py').read().split("progs['s1']")[0].replace("P=sys.argv[1]",""))
B='v->data == NULL || cerastes_owns_block(v->data)'
D='  v->data = (int *)malloc(sizeof(int));\n  if (v->data != NULL) { *v->data = 1; }\n'
progs={}
progs['t1w']=M(D,L(B),'    if (v->data != NULL) { free(v->data); }\n','')
progs['t2w']=M(D,L(B),'    t.n = i; if (i == 1) { free(v->data); break; }\n','')
progs['t3w']=M(D,L(B),'    look(k); eat(v->data == NULL ? k : v->data);\n','')
progs['t4w']=M(D,L(B),'    (*pv)->data = NULL;\n','')
progs['t5w']=M(D,L(B,'k[0] == 0 || cerastes_owns_block((*pv)->data)'),'','')  # one block claimed twice
progs['t6w']=M(D,L('k[1] == 1 || k[0] == 1'),'','  CERASTES_CHECK(v->n == 8); // wrong\n')
progs['t7']=M(D,L(B),'    struct buf q = {NULL, i}; t.n = q.n; look(&t.n); look(&k[1]);\n','  CERASTES_CHECK(k[0] == 1 && k[1] == 0);\n')
progs['t7w']=M(D,L(B),'    struct buf q = {NULL, i}; t.n = q.n; look(&t.n); look(&k[1]); k[1] = 4;\n','  CERASTES_CHECK(k[1] == 0); // wrong\n')
H=H.replace('look(&t.n)','look(&k[0])')
for n in progs: progs[n]=progs[n].replace('look(&t.n)','look(&k[0])')
# kept value of a struct array through a pointer into it that S15's atom holds
progs['u1w']=H+f'''int main(void)
{{
  struct one v[3] = {{{{1, 2}}, {{3, 4}}, {{5, 6}}}};
  struct one *c = &v[0];
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_INVARIANT(c == &v[0])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ v[i].y = 9; c->y = 8; i++; }}
  CERASTES_CHECK(v[0].y == 2); // wrong
  return 0;
}}
'''
progs['u2w']=H+f'''void set(struct one *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) {{ p->y = 0; }}
int main(void)
{{
  struct one v[3] = {{{{1, 2}}, {{3, 4}}, {{5, 6}}}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ v[i].y = 9; set(&v[0]); i++; }}
  CERASTES_CHECK(v[0].y == 2); // wrong
  return 0;
}}
'''
progs['u3w']=H+f'''struct ar {{ const int t[2]; int m[2]; }};
void set(struct ar *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) {{ p->m[0] = 0; }}
int main(void)
{{
  struct ar a = {{{{1, 2}}, {{3, 4}}}};
  struct ar b = {{{{1, 2}}, {{3, 4}}}};
  int i = 0;
{L()}  while (i < 3) {{ set(&a); i++; }}
  CERASTES_CHECK(b.m[0] == 3 && b.t[0] == 1);
  CERASTES_CHECK(a.m[0] == 3); // wrong
  return 0;
}}
'''
progs['u4']=progs['u3w'].replace('  CERASTES_CHECK(a.m[0] == 3); // wrong\n','')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
