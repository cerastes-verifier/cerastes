import sys
P=sys.argv[1]
H='''#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; long n; };
struct one { const int x; int y; };
void eat(const int *p) CERASTES_REQUIRES(cerastes_reads(*p));
void look(const int *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
int *get(void) CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r));
CERASTES_PURE bool nn(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
'''
LOOP3='''  CERASTES_INVARIANT(0 <= i && i <= 3)
%s  CERASTES_DECREASES(3 - i)
'''
def L(*inv): return LOOP3 % ''.join('  CERASTES_INVARIANT(%s)\n'%x for x in inv)
progs={}
def M(pre,inv,body,post,ret='  free(v->data);\n  free(v);\n  return 0;\n'):
    return H+f'''int main(void)
{{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {{ return 0; }}
  v->n = 7;
  struct buf **pv = &v;
  struct buf t = {{NULL, 5}};
  int k[2] = {{1, 0}};
{pre}  int i = 0;
{inv}  while (i < 3) {{
{body}    i++;
  }}
{post}{ret}}}
'''
B='v->data == NULL || cerastes_owns_block(v->data)'
progs['s1']=M('',L(B),'    (*pv)->n = i;\n','  CERASTES_CHECK(t.n == 5);\n')
progs['s1w']=M('',L(B),'    (*pv)->n = i;\n','  CERASTES_CHECK(v->n == 7); // wrong\n')
progs['s2w']=M('',L(B),'    free(v->data); v->data = (int *)malloc(sizeof(int));\n','  if (v->data != NULL) { CERASTES_CHECK(*v->data == 0); } // wrong: not a value\n')
progs['s3w']=M('',L('k[0] == 0 || '+B.split(' || ')[1]),'','')          # claim false: v->data is NULL
progs['s4w']=M('',L('k[0] == 1 || cerastes_owns_block(v->data)'),'    k[0] = 0;\n','') # false after the first iteration
progs['s5w']=M('',L(B),'    t.n = i;\n    v->data = NULL;\n    v->data = get();\n','')  # leak on the second iteration
progs['s6w']=M('',L(B),'    struct buf *z CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf)); if (z == NULL) { break; } *pv = z;\n','') # leak
progs['s7w']=M('',L(B),'    if (v->data != NULL) { free(v->data); }\n','')  # double free / dangling
progs['s8']=M('',L(B),'    if (v->data != NULL) { free(v->data); v->data = NULL; }\n    t.n = 5;\n','')
progs['s9w']=M('',L(B),'    v->data = get();\n    if (i == 1) { break; }\n','') # leak in 2nd iteration
# a const member beside
progs['s10w']=M('  struct one a = {3, 4};\n  struct one *c = &a;\n  eat(&a.x);\n',L(B,'k[0] == 0 || cerastes_owns(*c)'),'    (*pv)->n = i;\n','')
progs['s11w']=M('  struct one a = {3, 4};\n  struct one *c = &a;\n',L(B,'v->n == 0 || cerastes_owns(*c)'),'    eat(&c->y); (*pv)->n = 1;\n','')
# named amounts: the loop lends two cells of the owner and one of a kept local
progs['s12w']=M('',L(B),'    look(&t.n == NULL ? k : k + 1); eat(k); \n','  k[0] = 3; // wrong: a share is gone\n')
# the capped/quantified call on the array, kept share
progs['s13w']=M('',L(B,'i == 5 || cerastes_forall(nn, k, 2)'),'    k[1] = -1;\n','') # not preserved
progs['s14w']=M('',L(B,'cerastes_forall(nn, k, 2) || v->n == 7'),'    k[1] = -1; v->n = 8;\n','') # not preserved
for n,t in progs.items(): open(f'{P}/{n}.c','w').write(t)
print(' '.join(f'{P}/{n}.c' for n in progs))
