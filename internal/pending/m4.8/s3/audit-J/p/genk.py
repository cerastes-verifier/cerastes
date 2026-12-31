import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct PP { int *p; int k; };
struct S { int a[3]; int b[3]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int zero(const int *p) { return 0; }
CERASTES_PURE int isnull(const int *p) { return p == NULL ? 1 : 0; }
CERASTES_PURE int len(const int *a, int n) CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n)) { return n; }
'''
def G(inv,where='inv',decl='int *p = (int *)malloc(sizeof(int));\n  if (p == NULL) { return 0; }\n  int *q = p;\n  free(p);\n'):
    a='' ; b=''
    if where=='inv': a=f'  CERASTES_INVARIANT({inv})\n'
    else: b=f'  CERASTES_CHECK({inv});\n'
    return H+f'''int main(void)
{{
  int w[3] = {{1, 2, 3}};
  int c = 0;
  struct PP s = {{NULL, 0}};
  {decl}  s.p = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
{a}  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
{b}  return w[0] * 0 + s.k * 0 + (q == NULL) * 0;
}}
'''
progs={}
ARGS={'k1':'cerastes_forall(nn, w, (int)(q - p))','k2':'cerastes_forall(nn, w, zero(p))','k3':'cerastes_forall(nn, w, isnull(p))','k4':'cerastes_forall(nn, s.p, 0)','k5':'cerastes_forall(nn, w, len(p, 0))',
 'k6':'cerastes_forall(nn, w, p ? 1 : 0)','k7':'cerastes_forall(nn, w, !p)','k8':'cerastes_forall(nn, c ? w : p, 0)','k9':'cerastes_forall(nn, w, p == q ? 1 : 2)','k10':'cerastes_forall(nn, w, len(p + 1, 0))','k11':'cerastes_forall(nn, w, zero(p + 1))'}
for n,a in ARGS.items():
    progs[n]=G('c > 0 || '+a); progs[n+'c']=G('c > 0 || '+a,'check'); progs[n+'t']=G('c > 0 ? c == 7 : '+a)
    progs[n+'o']=G(a)            # the old position, for the base
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(progs))
