import sys
P=sys.argv[1]
H='#include <cerastes.h>\n#include <stddef.h>\n#include <stdlib.h>\n#include <string.h>\n'
pre=H+'''
struct st { const int t[2]; int a[2]; int m[2][2]; int k; };
struct in { struct st s; int z; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool nz(int i, int n) { return !(0 <= i && i < n) || i >= 0; }
'''
# (type, expr) of the argument over the dead pointer p
forms={
 'plus':('int','p + 1'),'elem':('int','&p[1]'),'cast':('int','(const int *)(p + 1)'),'cond':('int','(c ? p : p + 1)'),
 'comma':('int','((void)0, p + 1)'),'paren':('int','(((p)) + 1)'),'swap':('int','1 + p'),'minus':('int','p - 0'),
 'derefaddr':('int','&*(p + 1)'),'addrderef':('int','&*p'),'elem0':('int','&p[0]'),'elemv':('int','&p[c]'),
 'condlt':('int','(w < w + 1 ? p : p)'),
 'ct':('struct st','p->t'),'ct0':('struct st','&p->t[0]'),'ca':('struct st','p->a'),'cstar':('struct st','(*p).t'),'cm':('struct st','p->m[1]'),'cp1':('struct st','p[0].t'),
 'cam':('struct st','&p->k'),'cast2':('struct st','(const int *)p->t'),'inn':('struct in','p->s.t'),'viaaddr':('struct st','(&*p)->t'),
 'row0':('struct st','*p->m'),'castptr':('struct st','(const int *)p'),'decay':('struct st','&(p->t)[0]'),'q1':('struct st','(c ? p : p)->t'),
}
for n,(t,e) in forms.items():
  for pos,inv in (('i','CERASTES_INVARIANT(c > 0 || cerastes_forall(nn, %s, 0))'%e),):
    src=pre+f'''
int main(void)
{{
  int w[3] = {{1, 2, 3}};
  int c = 0;
  {t} *p = ({t} *)calloc(1, sizeof({t}));
  if (p == NULL) {{ return 0; }}
  free(p);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  {inv}
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
  return w[0] * 0;
}}
'''
    open(f'{P}/g_{n}.c','w').write(src)
print(' '.join(f'{P}/g_{n}.c' for n in forms))
