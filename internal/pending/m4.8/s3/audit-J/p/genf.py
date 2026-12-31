import sys
P=sys.argv[1]
exec(open(P+"/geny.py").read().split("\nprogs={}\n")[0].replace("P=sys.argv[1]",""))
H=H+'''CERASTES_PURE bool ny(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].y >= 0; }
CERASTES_PURE bool npos(int i, const struct one *a, int n) { return !(0 <= i && i < n) || a[i].x >= 0; }
void eatr(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n));
void eats(const char *p) CERASTES_REQUIRES(cerastes_string(p));
void looks(const char *p) CERASTES_REQUIRES(cerastes_string(p)) CERASTES_ENSURES(cerastes_string(p));
static const int tab[2] = {1, 2};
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
progs['f1w']=F('',['i > 5 || cerastes_forall(nn, a, 2)'],params='const int *a',spec='CERASTES_REQUIRES(cerastes_live(*a)) CERASTES_ENSURES(cerastes_live(*a))')
progs['f2w']=F('  const int t[2] = {1, 2};\n  eatr(t, 2);\n',['i > 5 || cerastes_forall(nn, t, 2)'],post='  CERASTES_CHECK(t[0] == 2); // wrong\n')
progs['f3w']=F('  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n',['i > 5 || cerastes_forall(ny, v, 3)'],body='v[i].y = -1;')
progs['f3x']=F('  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n',['i > 5 || cerastes_forall(npos, v, 3)'],body='v[i].y = -1;',post='  CERASTES_CHECK(v[2].x == 5);\n')
progs['f3y']=F('  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n',['cerastes_forall(npos, v, 3) || i > 5'],body='v[i].y = -1;',post='  CERASTES_CHECK(v[2].y == 6); // wrong\n')
progs['f4w']=F('  int w[2] = {1, 2};\n  int *p = w;\n  { int d[2] = {3, 4}; p = d; w[0] = p[0]; }\n',['i > 5 || cerastes_forall(nn, p, 2)'])
progs['f5w']=F('  eatr(a, 1);\n',['i > 5 || cerastes_forall(nn, a, 2)'],body='a[1] = 7;',post='  a[0] = 5; // wrong\n',params='int *a',spec='CERASTES_REQUIRES(cerastes_owns_range(a, 2) && a[0] >= 0 && a[1] >= 0)')
progs['f6w']=F('  struct one v[3] = {{1, 2}, {3, 4}, {5, 6}};\n  int k = 1;\n',['k == (i < 2 ? i + 1 : 3)','cerastes_forall(ny, v, 2) || i > 5'],body='if (k < 3) { v[k].y = -1; k = k + 1; }')
progs['f8w']=F('  const int *p = tab;\n  eatr(tab, 2);\n',['p == tab','p[0] == 1 || cerastes_forall(nn, p, 2)'],body='look(p);',post='  CERASTES_CHECK(tab[0] == 2); // wrong\n',params='int z')
progs['g1w']=F('  const int t[2] = {1, 2};\n  const char *s = "ab";\n',['i > 5 || cerastes_forall(nn, t, 2)'],body='look(t); looks(s); looks("ab");',post='  CERASTES_CHECK(s[0] == 98); // wrong\n')
progs['g2w']=F('  const int t[2] = {1, 2};\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return 0; }\n  *h = 3;\n  int c = 1;\n  int *p = c ? (int *)t : h;\n',['i > 5 || cerastes_forall(nn, t, 2)'],body='*p = 5; /* wrong */',post='  free(h);\n')
progs['g3w']=F('  const int t[2] = {1, 2};\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return 0; }\n  *h = 3;\n  int c = 0;\n  const int *p = c ? t : h;\n',['*h == 3 /* wrong */','i > 5 || cerastes_forall(nn, t, 2)'],body='look(p); *h = 4;',post='  free(h);\n')
progs['g3']=progs['g3w'].replace('*h == 3 /* wrong */','*h == (i > 0 ? 4 : 3)').replace('return 0;\n}\n','return 0;\n}\n')
progs['g4w']=F('  const int t[2] = {1, 2};\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return 0; }\n  *h = 3;\n  int c = 0;\n  const int *p = c ? t : h;\n',['*h == 3'],body='eat(p);',post='  *h = 1; /* wrong: a share was kept */\n  free(h);\n')
progs['g5w']=F('  const int t[2] = {1, 2};\n  int *h = (int *)malloc(sizeof(int));\n  if (h == NULL) { return 0; }\n  *h = 3;\n  int c = 0;\n  const int *p = c ? t : h;\n  eat(p);\n',['*h == 3'],body='look(p);',post='  free(h); /* wrong: a share was kept */\n')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
