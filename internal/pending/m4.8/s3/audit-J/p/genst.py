import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct two { char a[4]; char b[4]; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ng(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 0; }
'''
progs={}
def F(ens,body='return y;',use=''):
    return H+f'''char *mv(const char *x, char *y, const int *w)
    CERASTES_REQUIRES(cerastes_string(x) && cerastes_string(y) && cerastes_reads_range(w, 2) && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(r, cerastes_string(x) && cerastes_string(y) && cerastes_reads_range(w, 2) && {ens})
{{
  (void)x; (void)w;
  {body}
}}
int main(void)
{{
  char sa[4] = "abc";
  char sb[4] = "de";
  int w[2] = {{1, 2}};
  char *p = mv(sa, sb, w);
{use}  return w[0] * 0 + (p == NULL) * 0;
}}
'''
IN='(r == NULL || (x <= r && r <= x + cerastes_strlen(x)))'
progs['st1w']=F(IN)                                                         # y is no address in x
progs['st2w']=F('(r == NULL || x <= r)')
progs['st3w']=F('(r == NULL || x <= r || cerastes_forall(ng, w, 2))')
progs['st4w']=F('(cerastes_forall(ng, w, 2) || x <= r)')
progs['st5w']=F('(r == NULL ? cerastes_forall(ng, w, 2) : x <= r)')
progs['st6']=F('(cerastes_forall(nn, w, 2) || x <= r)')
progs['st7w']=F('(cerastes_forall(nn, w, 2) || x <= r)',use='  if (p != NULL) { long d = p - sa; w[0] = d > 100; } // wrong: two members, or nothing known\n')
progs['st8']=F('(r == NULL || (x <= r && r <= x + cerastes_strlen(x))) && (cerastes_forall(nn, w, 2) || r == NULL)',body='return (char *)x;',use='  if (p != NULL) { long d = p - sa; w[0] = d > 100; }\n')
progs['st9w']=F('(r == NULL || !(r < x))',use='  if (p != NULL) { long d = p - sa; w[0] = d > 100; } // wrong: C order says nothing of one array\n')
progs['st10w']=F('(r == NULL || !(x < r))')   # wrong only if x < r is C's order: s.a before s.b is not known inside mv, so it cannot be proved
# dead pointers left of || in a contract, and a length
def D(ens,typ='int *p',req='cerastes_owns_block(p)',extra=''):
    return H+f'''void g({typ}, int z, const int *w)
    CERASTES_REQUIRES({req} && cerastes_reads_range(w, 2))
    CERASTES_ENSURES(cerastes_reads_range(w, 2) && ({ens} || z > 0))
{{
  free(p);
}}
int main(void) {{ return 0; }}
'''
for n,e in {'dl1':'cerastes_forall(nn, p + 1, 0)','dl2':'cerastes_forall(nn, &p[1], 0)','dl3':'cerastes_forall(nn, w, p == NULL ? 1 : 2)','dl4':'cerastes_forall(nn, p, 0)'}.items(): progs[n]=D(e)
def Q(inv,where):
    a=f'  CERASTES_INVARIANT({inv})
' if where=='i' else ''; b=f'  CERASTES_CHECK({inv});
' if where=='c' else ''
    return H+f'''void h(const char *s, const int *w, int c)
    CERASTES_REQUIRES(cerastes_string(s) && cerastes_reads_range(w, 2) && c == 0 && w[0] >= 0 && w[1] >= 0)
    CERASTES_ENSURES(cerastes_string(s) && cerastes_reads_range(w, 2))
{{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
{a}  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
{b}}}
int main(void) {{ return 0; }}
'''
for k,e in enumerate(['cerastes_forall(nn, w, (int)cerastes_strlen(s))','cerastes_forall(nn, w, cerastes_strlen(s) == 0 ? 1 : 2)']):
    progs[f'sl{k}i']=Q('c > 0 || '+e,'i'); progs[f'sl{k}c']=Q('c > 0 || '+e,'c'); progs[f'sl{k}a']=Q('c > 0 ? c == 7 : '+e,'i')
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(progs))
