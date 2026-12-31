import sys
P=sys.argv[1]
exec(open(P+'/gens.py').read().split("progs['s1']")[0].replace("P=sys.argv[1]",""))
H=H+'''CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
CERASTES_PURE int cnt(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n) && cerastes_forall(nn, a, n)) { return n; }
struct S { int a[3]; int b[3]; };
'''
progs={}
B='v->data == NULL || cerastes_owns_block(v->data)'
progs['pf1w']=H+'''CERASTES_PURE int three(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_forall(ng, a, n) || r == 5) // wrong
{ return 3; }
int main(void) { int w[2] = {1, 2}; int t = three(w, 2); CERASTES_CHECK(t == 5); return 0; }
'''
progs['pf2w']=H+'''CERASTES_PURE int three(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, r == 3 && (r > 0 ? cerastes_forall(ng, a, n) : r == 7)) // wrong
{ return 3; }
int main(void) { int w[2] = {1, 2}; int t = three(w, 2); CERASTES_CHECK(t == 9); return 0; }
'''
progs['pf3w']=H+'''int use(const int *w)
    CERASTES_REQUIRES(cerastes_reads_range(w, 2))
    CERASTES_REQUIRES(cerastes_forall(ng, w, 2) || cnt(w, 2) == 2) // cnt's own requires may not hold
    CERASTES_ENSURES(r, cerastes_reads_range(w, 2))
{ return 0; }
int main(void) { int w[2] = {1, -2}; int t = use(w); return t * 0; }
'''
progs['pf4w']=H+'''int use(const int *w)
    CERASTES_REQUIRES(cerastes_reads_range(w, 2))
    CERASTES_ENSURES(r, cerastes_reads_range(w, 2))
    CERASTES_ENSURES(r, cerastes_forall(ng, w, 2) || r == 1) // wrong
{ return 0; }
int main(void) { int w[2] = {1, -2}; int t = use(w); CERASTES_CHECK(t == 1); return 0; }
'''
# a break with the owner replaced
progs['b1w']=M('',L(B),'    if (i == 1) { free(v->data); free(v); v = NULL; break; }\n','  long z = v->n; // wrong: null\n  t.n = z;\n')
progs['b2w']=M('',L(B),'    if (i == 1) { free(v->data); v->data = NULL; break; }\n','  CERASTES_CHECK(v->data != NULL); // wrong\n')
progs['b3w']=M('',L(B),'    if (i == 1) { free(v->data); goto out; }\n','out:\n') # wrong: freed again
progs['b4w']=M('',L(B),'    if (i == 1) { struct buf *z = v; v = NULL; pv = &z; break; }\n','') # leak
progs['b5w']=M('',L(B,'k[0] == 1'),'    if (i == 1) { eat(&k[0]); break; }\n','  k[0] = 2; // wrong: a share is gone\n')
# ordering of members through the owner's block
progs['b6']=M('  int *x = NULL;\n',L(B),'','  CERASTES_CHECK((void *)0 == NULL);\n')
progs['b7w']=H+f'''void f(struct S *s, int n) CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s))
{{
  int *p = s->a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 6 && s->a <= p && p <= s->a + 3)
  CERASTES_DECREASES(6 - i)
  while (p < s->b && i < 6) {{ *p = 0; p++; i++; }} // wrong: at the end of `a` the order is not decided
}}
int main(void) {{ return 0; }}
'''
progs['b8']=progs['b7w'].replace('p < s->b && i < 6','p < s->a + 3 && i < 6')
progs['b9w']=H+f'''int f(const int *p, const int *q, const int *w)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && cerastes_reads_range(w, 2))
    CERASTES_REQUIRES(!(p < q) || cerastes_forall(nn, w, 2))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && cerastes_reads_range(w, 2))
{{
  return 0;
}}
int main(void)
{{
  struct S s = {{{{1, 2, 3}}, {{4, 5, 6}}}};
  int w[2] = {{1, -2}};
  int t = f(s.a, s.b, w); // wrong: s.a < s.b in C's order and w[1] < 0
  int u = f(s.b, s.a, w);
  return (t + u) * 0;
}}
'''
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(progs))
