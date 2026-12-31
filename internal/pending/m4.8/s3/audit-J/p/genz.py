import sys
P=sys.argv[1]
exec(open(P+"/genf.py").read().split("\nprogs={}\n")[0].split("exec(")[0].replace("P=sys.argv[1]",""))
exec(open(P+"/geny.py").read().split("\nprogs={}\n")[0].replace("P=sys.argv[1]",""))
H=H+'''void eats(const char *p) CERASTES_REQUIRES(cerastes_string(p));
void looks(const char *p) CERASTES_REQUIRES(cerastes_string(p)) CERASTES_ENSURES(cerastes_string(p));
void poke(struct one *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { p->y = 1; }
void two(int *p, int *q) CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*q)) CERASTES_ENSURES(cerastes_owns(*p) && cerastes_owns(*q)) { *p = 1; *q = 2; }
int *find(int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(r, cerastes_reads(*p) && r == p);
static const int tab[2] = {1, 2};
struct S gS;
'''
progs={}
def F(pre,inv,body='',post='',ret='0',params=None,spec=''):
    head=f'void f({params}) {spec}' if params else 'int main(void)'
    tail='}\nint main(void) { return 0; }\n' if params else f'  return {ret};\n}}\n'
    return H+f'''{head}
{{
{pre}  int i = 0;
{L(*inv)}  while (i < 3) {{ {body} i++; }}
{post}{tail}'''
AB='  struct one a = {3, 4};\n  struct one b = {5, 6};\n'
progs['z1']=F(AB+'  struct one *c = &a;\n',['cerastes_owns(*c)','c == &a || c == &b'],body='c->y = i; if (i == 1) { c = &b; }',post='  CERASTES_CHECK(a.x == 3 && b.x == 5);\n')
progs['z2']=F(AB+'  struct S s = {{1, 2, 3}, {4, 5, 6}};\n',[],body='poke(&a); s.a[i] = i; two(&s.b[0], &s.b[1]);',post='  CERASTES_CHECK(b.x == 5 && b.y == 6);\n')
progs['z3']=F(AB+'  const char *q = "ab";\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return 0; }\n  *h = 3;\n',['*h >= 0'],body='poke(&a); looks(q); look(&tab[1]); look(h); *h = i;',post='  CERASTES_CHECK(q[0] == 97 && tab[0] == 1 && b.y == 6);\n  free(h);\n')
progs['z4']=F('',['w[0] == 0 || cerastes_owns(*q)'],body='look(&q->x); look(&w[0]); look(&w[1]);',params='struct one *q, const int *w',spec='CERASTES_REQUIRES(cerastes_owns(*q) && cerastes_reads_range(w, 2)) CERASTES_ENSURES(cerastes_owns(*q) && cerastes_reads_range(w, 2))')
progs['z5']=F('  int *c = p;\n',['c == p'],body='c = find(p); look(c); gr(w, 2);',params='const int *w, int *p',spec='CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads_range(w, 2)) CERASTES_ENSURES(cerastes_reads(*p) && cerastes_reads_range(w, 2))')
progs['z6']=F('  int j = 0;\n',[],body='''
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    for (j = 0; j < 2; j++) { s->a[j] = i; look(&s->b[j]); looks("ab"); }
   ''',post='',params='struct S *s',spec='CERASTES_REQUIRES(cerastes_owns(*s)) CERASTES_ENSURES(cerastes_owns(*s) && s->b[0] == cerastes_old(s->b[0]))')
progs['z7']=F('  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n',[],body='v[i].y = 9; look(&v[i].x); poke(&v[2]);',post='  CERASTES_CHECK(v[0].x == 1 || v[0].x != 1);\n')
progs['z8']=F('  eats("ab");\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return; }\n  *h = 3;\n',[],body='*h = i; look(h);',post='  free(h);\n',params='int z')
progs['z9']=F('  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));\n  if (v == NULL) { return 0; }\n  struct buf t = {NULL, 5};\n'+AB,['v->data == NULL || cerastes_owns_block(v->data)'],body='if (v->data == NULL) { v->data = (int *)malloc(sizeof(int)); if (v->data != NULL) { *v->data = i; } } poke(&a); v->n = i;',post='  CERASTES_CHECK(b.x == 5 && b.y == 6);\n  free(v->data);\n  free(v);\n')
progs['z10']=F('',[],body='gS.a[i] = i; look(&gS.b[0]);',params='int z',spec='CERASTES_REQUIRES(cerastes_owns(gS)) CERASTES_ENSURES(cerastes_owns(gS) && gS.b[1] == cerastes_old(gS.b[1]))')
progs['z11']=H+f'''void set(struct ct *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) {{ p->y = 0; }}
int main(void)
{{
  struct ct a = {{{{1, 2}}, 3}};
  struct ct b = {{{{1, 2}}, 3}};
  int i = 0;
{L()}  while (i < 3) {{ set(&a); i++; }}
  CERASTES_CHECK(b.y == 3 && b.t[0] == 1);
  return 0;
}}
'''
progs['z12']=progs['z11'].replace('b.y == 3 && b.t[0] == 1','a.t[0] == 1').replace('struct ct b = {{1, 2}, 3};','')
progs['z13']=F(AB,[],body='poke(&a);',post='  CERASTES_CHECK(a.x == 3);\n')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
