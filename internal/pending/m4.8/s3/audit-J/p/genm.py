import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct T { int a; int b; long c; };
struct K { const int x; int y; int m[2]; };
int rd(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p) { return *p; }
int rdk(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(*p)) { return *p; }
int peek(const struct T *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a) { return p->a; }
int peekk(const struct K *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->m[0]) { return p->m[0]; }
int keepk(const struct K *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(p->m[0])) { return p->m[0]; }
int keept(const struct T *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, r == cerastes_old(p->a)) { return p->a; }
'''
progs={}
OT='CERASTES_REQUIRES(cerastes_owns(*s) && 0 <= s->a && s->a <= 100) CERASTES_ENSURES(cerastes_owns(*s))'
END='int main(void) { return 0; }\n'
progs['m1']=H+f'''void f(struct T *s) {OT}
{{
  CERASTES_INVARIANT(0 <= s->a && s->a <= 100)
  CERASTES_DECREASES(s->a)
  while (rd(&s->a) > 0) {{ s->a = s->a - 1; }}
  CERASTES_CHECK(s->a == 0);
}}
'''+END
progs['m1w']=progs['m1'].replace('CHECK(s->a == 0);','CHECK(s->a == 1); // wrong')
progs['m2w']=progs['m1'].replace('rd(&s->a) > 0','rdk(&s->a) > 0 /* wrong: a share is kept */')
progs['m3']=progs['m1'].replace('rd(&s->a) > 0','peek(s) > 0')
progs['m3w']=progs['m1'].replace('rd(&s->a) > 0','keept(s) > 0 /* wrong: a share is kept */')
progs['m4w']=H+f'''void f(struct T *s) {OT}
{{
  long c0 = s->c;
  CERASTES_INVARIANT(0 <= s->a && s->a <= 100)
  CERASTES_DECREASES(s->a)
  do {{ if (s->a == 0) {{ break; }} s->a = s->a - 1; s->c = 5; }} while (peek(s) > 0 && rd(&s->b) == rd(&s->b));
  CERASTES_CHECK(s->c == c0); // wrong
}}
'''+END
OK='CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s))'
def KL(body,inv='cerastes_owns(*c)',post=''):
    return H+f'''void f(struct K *s) {OK}
{{
  struct K *c = s;
  int t = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT({inv})
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ {body} i++; }}
  t = t * 0;
{post}}}
'''+END
progs['m5']=KL('t = peekk(c); t = peekk(s); t = rd(&c->x) - rd(&c->x);')
progs['m5w']=KL('t = keepk(c); /* wrong: a share is kept */')
progs['m6w']=KL('t = rdk(&c->x); /* wrong: a share is kept */')
progs['m7w']=KL('c->m[0] = i; t = peekk(c); CERASTES_CHECK(t == 0); /* wrong on the second iteration */')
progs['m8w']=KL('t = peekk(c) + rd(&c->x); c->y = t;',inv='cerastes_owns(*c) && c->y == cerastes_old(s->y) /* wrong */')
progs['m9w']=KL('t = rd(&c->x); c = NULL; /* wrong */')
progs['m10']=KL('if (c != NULL) { t = peekk(c); c = NULL; }',inv='c == NULL || cerastes_owns(*c)')
progs['m10w']=KL('if (c != NULL) { t = keepk(c); c = NULL; }',inv='c == NULL || cerastes_owns(*c)') 
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
