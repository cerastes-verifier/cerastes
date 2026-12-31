import sys
P=sys.argv[1]
H='#include <cerastes.h>\n#include <stddef.h>\n#include <stdlib.h>\n'
progs={}
EAT='void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));\nvoid look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));\nvoid eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));\n'
LOOP3='''  CERASTES_INVARIANT(0 <= i && i <= 3)
%s  CERASTES_DECREASES(3 - i)
'''
def L(*inv): return LOOP3 % ''.join('  CERASTES_INVARIANT(%s)\n'%x for x in inv)
for q in ('','const '):
  k='c' if q else 'n'
  progs['w1'+k]=H+EAT+f'''struct ga {{ {q}int a[2]; }};
struct ga gs = {{{{1, 2}}}};
void f(void) CERASTES_REQUIRES(cerastes_reads(gs)) CERASTES_ENSURES(cerastes_reads(gs))
{{
  struct ga *c = &gs;
  int i = 0;
{L('cerastes_owns(*c) /* wrong */')}  while (i < 3) {{ i++; }}
}}
int main(void) {{ return 0; }}
'''
  progs['w2'+k]=H+EAT+f'''struct ga {{ {q}int a[2]; }};
int main(void)
{{
  struct ga s = {{{{1, 2}}}};
  struct ga t = {{{{3, 4}}}};
  eatr(t.a, 2);
  struct ga *c = &s;
  int i = 0;
{L('cerastes_owns(*c) /* wrong from the second iteration on */')}  while (i < 3) {{ c = &t; i++; }}
  return 0;
}}
'''
  progs['w3'+k]=H+EAT+f'''struct one {{ {q}int x; int y; }};
void f(struct one *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q))
{{
  struct one *c = q;
  int i = 0;
{L('cerastes_owns(*c)')}  while (i < 3) {{ eat(&c->x); /* wrong: a share of x is kept */ i++; }}
}}
int main(void) {{ return 0; }}
'''
  progs['w4'+k]=H+EAT+f'''struct one {{ {q}int x; int y; }};
void f(struct one *q) CERASTES_REQUIRES(cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*q))
{{
  struct one *c = q;
  int i = 0;
{L('i > 0 || cerastes_owns(*c)')}  while (i < 3) {{ if (i == 0) {{ look(&c->x); eat(&c->x); }} i++; }}
}} /* wrong: a share of x was kept */
int main(void) {{ return 0; }}
'''
  progs['w5'+k]=H+EAT+f'''struct one {{ {q}int x; int y; }};
int main(void)
{{
  struct one a = {{1, 2}};
  struct one b = {{3, 4}};
  eat(&b.y);
  struct one *c = &a;
  int i = 0;
{L('cerastes_owns(*c)')}  while (i < 3) {{ c = &b; i++; }} /* wrong: b.y is not whole */
  return 0;
}}
'''
# w6: conditional argument in a loop: the temporary is of this iteration
progs['w6']=H+EAT+f'''struct m {{ int a[2]; int n; }};
int get(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) {{ return *p; }}
int main(void)
{{
  int v[2] = {{5, 6}};
  int c = 0;
  int i = 0;
  int t = 5;
{L('c == (i > 0 ? 1 : 0)','t == 5 /* wrong on the second iteration */')}  while (i < 3) {{ t = get(&v[c ? 1 : 0]); c = 1; i++; }}
  return v[0] * 0;
}}
'''
# w7: a literal and a heap cell; the write goes through a pointer that may be the literal's
progs['w7']=H+f'''int main(void)
{{
  char *h = (char *)malloc(1);
  if (h == NULL) {{ return 0; }}
  *h = 'a';
  int c = 0;
  char *p = c ? h : (char *)"abc";
  int i = 0;
{L()}  while (i < 3) {{ *p = 'x'; /* wrong */ i++; }}
  free(h);
  return 0;
}}
'''
# w8: S20 item 1's global, its array lent whole in the loop, value kept?
progs['w8']=H+f'''struct ga {{ int a[2]; }};
struct ga gs = {{{{1, 2}}}};
void inc(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 0) CERASTES_ENSURES(cerastes_owns_range(p, n)) {{ p[0] = 9; }}
void f(void) CERASTES_REQUIRES(cerastes_owns(gs.a) && gs.a[0] == 1) CERASTES_ENSURES(cerastes_owns(gs.a))
{{
  int i = 0;
{L()}  while (i < 3) {{ inc(gs.a, 2); i++; }}
  CERASTES_CHECK(gs.a[0] == 1); // wrong
}}
int main(void) {{ return 0; }}
'''
progs['w9']=H+f'''struct ga {{ int a[2]; int b[2]; }};
struct ga gs = {{{{1, 2}}, {{3, 4}}}};
void inc(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) {{ *p = 9; }}
void f(int *q) CERASTES_REQUIRES(cerastes_owns(gs.a) && gs.a[0] == 1 && q == gs.a) CERASTES_ENSURES(cerastes_owns(gs.a))
{{
  int i = 0;
{L()}  while (i < 3) {{ inc(&q[0]); i++; }}
  CERASTES_CHECK(gs.a[0] == 1); // wrong
}}
int main(void) {{ return 0; }}
'''
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
