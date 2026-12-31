import sys
P=sys.argv[1]
H='#include <cerastes.h>\n#include <stddef.h>\n#include <stdlib.h>\n#include <string.h>\n'
pre=H+'''
struct st { const int t[2]; int a[2]; int m[2][2]; int k; };
struct in { struct st s; int z; };
struct el { const int id; int v; };
struct cel { struct el e[2]; int z; };
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool ne(int i, const struct el *a, int n) { return !(0 <= i && i < n) || a[i].id >= 0; }
'''
S0='{{1,2},{1,2},{{1,2},{3,4}},5}'
forms={
 'ct':('struct st',S0,'nn','p->t'),'ct0':('struct st',S0,'nn','&p->t[0]'),'ca':('struct st',S0,'nn','p->a'),'cstar':('struct st',S0,'nn','(*p).t'),'cm':('struct st',S0,'nn','p->m[1]'),'cp1':('struct st',S0,'nn','p[0].t'),
 'cam':('struct st',S0,'nn','&p->k'),'cast2':('struct st',S0,'nn','(const int *)p->t'),'inn':('struct in','{'+S0+',1}','nn','p->s.t'),'viaaddr':('struct st',S0,'nn','(&*p)->t'),
 'row0':('struct st',S0,'nn','*p->m'),'castptr':('struct st',S0,'nn','(const int *)p'),'decay':('struct st',S0,'nn','&(p->t)[0]'),'q1':('struct st',S0,'nn','(c ? p : p)->t'),
 'el':('struct el','{1,2}','ne','p'),'ela':('struct cel','{{{1,2},{3,4}},5}','ne','p->e'),'ela1':('struct cel','{{{1,2},{3,4}},5}','ne','&p->e[0]'),
 'elid':('struct el','{1,2}','nn','&p->id'),'elpid':('struct el','{1,2}','nn','&(*p).id'),
}
for n,(t,init,fn,e) in forms.items():
    src=pre+f'''
int main(void)
{{
  int w[3] = {{1, 2, 3}};
  int c = 0;
  {t} *p = NULL;
  {{
    {t} dead = {init};
    p = &dead;
    w[1] = 5;
  }}
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && c == 0)
  CERASTES_INVARIANT(c > 0 || cerastes_forall({fn}, {e}, 0))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {{ i++; }}
  return w[0] * 0;
}}
'''
    open(f'{P}/h_{n}.c','w').write(src)
print(' '.join(f'{P}/h_{n}.c' for n in forms))
