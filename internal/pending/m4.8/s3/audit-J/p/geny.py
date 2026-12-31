import sys
P=sys.argv[1]
exec(open(P+'/gens.py').read().split("progs={}")[0].replace("P=sys.argv[1]",""))
H=H+'''CERASTES_PURE bool ne(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].x == 99; }
CERASTES_PURE bool nv(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] == 99; }
void gr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n)) CERASTES_ENSURES(cerastes_reads_range(p, n));
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);
struct S { int a[3]; int b[3]; };
struct ct { const int t[2]; int y; };
'''
progs={}
# (Y) a trusted contract says a const leaf through a quantifier
def Y(ens,req='cerastes_owns(*p)',typ='struct one',use='p->x'):
    return H+f'''void g({typ} *p, int z) CERASTES_REQUIRES({req}) CERASTES_ENSURES({ens});
int main(void)
{{
  {typ} *p = ({typ} *)malloc(sizeof({typ}));
  if (p == NULL) {{ return 0; }}
  *(int *)&{use} = 3; p->y = 0;
  g(p, 0);
  CERASTES_CHECK(1 == 2); // wrong
  free(p);
  return 0;
}}
'''
K='cerastes_owns(*p) && p->x == cerastes_old(p->x)'
progs['y1w']=Y(K+' && cerastes_forall(ne, p, 1)')
progs['y2w']=Y(K+' && (cerastes_forall(ne, p, 1) || z > 0)')
progs['y3w']=Y(K+' && (z > 0 || cerastes_forall(ne, p, 1))')
progs['y4w']=Y(K+' && (cerastes_forall(nv, &p->x, 1) || z > 0)')
KT='cerastes_owns(*p) && p->t[0] == cerastes_old(p->t[0]) && p->t[1] == cerastes_old(p->t[1])'
progs['y5w']=Y(KT+' && (cerastes_forall(nv, p->t, 2) || z > 0)',typ='struct ct',use='p->t[0]')
progs['y6w']=Y(KT+' && (z > 0 ? p->y == 0 : cerastes_forall(nv, p->t, 2))',typ='struct ct',use='p->t[0]')
progs['y7w']=Y(K+' && (z > 0 || p->x == 99)')
# (D) once-invariants
progs['d1w']=H+'''void f(struct one *q, int *a) CERASTES_REQUIRES(cerastes_reads(*q) && cerastes_owns(*a) && *a == 1) CERASTES_ENSURES(cerastes_reads(*q) && cerastes_owns(*a))
{
  int i = 0;
  CERASTES_INVARIANT(*a == 0 || cerastes_owns(*q)) // wrong
  do { i++; } while (0);
}
int main(void) { return 0; }
'''
progs['d2w']=H+'''int main(void)
{
  int w[2] = {1, 2};
  struct S s = {{1, 2, 3}, {4, 5, 6}};
  int *x = s.a;
  int *y = s.b;
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(nv, w, 2) || x < y) // wrong: S
  do { i++; } while (0);
  return s.a[0] * 0 + s.b[0] * 0 + w[0] * 0 + *x * 0 + *y * 0;
}
'''
# (P/E6) obligations of a conditional argument
def N(cond,pre=''):
    return H+f'''int main(void)
{{
  int v[2] = {{5, 6}};
  int u[2] = {{7, 8}};
  int c = 2147483647;
  int un;
  int *x = v;
  int *y = u;
{pre}  int i = 0;
{L()}  while (i < 3) {{ gr(&v[{cond} ? 1 : 0], 1); look(&v[{cond} ? 1 : 0]); i++; }}
  return *x * 0 + *y * 0 + c * 0;
}}
'''
progs['n1w']=N('x < y')
progs['n2w']=N('c + 1 > 0')
progs['n3w']=N('un > 0')
progs['n4']=N('c > 0')
progs['n5w']=N('i < 3 && x < y')
progs['n6w']=N('rd(x < y ? x : y) > 0')
# a call's argument orders two members in a loop, value used wrongly
progs['n7w']=H+f'''int main(void)
{{
  struct S s = {{{{1, 2, 3}}, {{4, 5, 6}}}};
  int v[2] = {{5, 6}};
  int *x = s.a;
  int *y = s.b;
  int t = 0;
  int i = 0;
{L('t == 0 || t == 5 /* wrong: 6 */')}  while (i < 3) {{ t = rd(&v[x < y ? 1 : 0]); i++; }}
  return *x * 0 + *y * 0 + v[0] * 0;
}}
'''
progs['n8']=progs['n7w'].replace('t == 5 /* wrong: 6 */','t == 6')
# x at its end against y: undecided
progs['n9w']=progs['n7w'].replace('int *x = s.a;','int *x = s.a + 3;').replace('t == 5 /* wrong: 6 */','t == 6 /* undecided */').replace('*x * 0 + ','')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
