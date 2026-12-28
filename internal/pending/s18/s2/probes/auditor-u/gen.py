import random, sys
seed=int(sys.argv[1]); n=int(sys.argv[2]); out=sys.argv[3]
r=random.Random(seed)
PRE='''#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
enum colour { RED, GREEN = 5 };

int same(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int peek(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->value))
    CERASTES_ENSURES(r, cerastes_owns(q->value) && r == q->value)
{
  return q->value;
}

'''
ATOMS=['a','b','!a','k > 0','k == 2','k != -1','k >= 0','ch == 120','ch','u > 0','u','p != NULL','p == NULL','p','a == b','(a != 0) == (b != 0)','f','!f','f == true','e == GREEN','l > k','0 < k','NULL != p','(a && b)','(a || b)','!(a && b)','!(a || f)','sh < 4','a > b','(k > 0 && b)','n != NULL','!(n == NULL)','u > 7u']
def atom(): return r.choice(ATOMS)
def one(): return r.choice(['n->next->value > 0','n->next->value','peek(n->next) > 0','n->next->value == k','n->next->next != NULL'])
def two(): return '(n->next->next != NULL && n->next->next->value > 0)'
def write(): return r.choice(['(a = b)','(k = 3, k > 2)','(a = 0, !a)','(f = !f)','((b = a) != 0)','(k = b, a)'])
def ex(d,w):
    if d==0:
        x=r.random()
        if x<0.45: return one()
        if x<0.58: return two()
        if x<0.68 and w: return write()
        return atom()
    x=r.random()
    if x<0.36: return '(%s && %s)'%(ex(d-1,w) if r.random()<0.5 else atom(),ex(d-1,w))
    if x<0.66: return '(%s || %s)'%(ex(d-1,w) if r.random()<0.5 else atom(),ex(d-1,w))
    if x<0.80: return '(%s ? %s : %s)'%(atom() if r.random()<0.7 else ex(d-1,w),'(%s) != 0'%ex(d-1,w),'(%s) != 0'%ex(d-1,w))
    if x<0.92: return '!(%s)'%ex(d-1,w)
    return ex(d-1,w)
SIG='''int g%d(struct node *n, int a, int b, int k, bool f, char ch, unsigned u, enum colour e, long l, short sh)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int z = 0;
  int *p = NULL;
  if (u > 9u) {
    p = &z;
  }
  int v = 0;
'''
def body(i):
    form=r.randrange(12)
    w=form not in (6,7)
    e=ex(r.choice([1,2,2,2,3]),w)
    while 'n->next' not in e: e=ex(2,w)
    e2=ex(1,w)
    if form in (6,7): e=e.replace('peek(n->next)','n->next->value')
    if form==0: s='v = %s;'%e
    elif form==1: s='int x = %s;\n  v = x;'%e
    elif form==2: s='return %s;'%e
    elif form==3: s='if (%s) {\n    a = 0;\n    b = 1;\n    k = 0;\n    v = 1;\n  }'%e
    elif form==4: s='switch ((%s) ? 1 : 0) {\n  case 0:\n    a = 0;\n    k = 1;\n    v = 2;\n    break;\n  default:\n    break;\n  }'%e
    elif form==5: s='v = same(%s);'%e
    elif form==6: s='CERASTES_CHECK((%s) || true);'%e
    elif form==7: s='v = 1;\n  CERASTES_GHOST(int g = (%s) ? 1 : 0);'%e
    elif form==8: s='v = %s, v = %s;'%(e,e2)
    elif form==9: s='n->value = %s;'%e
    elif form==10: s='%s ? (void)(v = n->next->value) : (void)(v = %s);'%(atom(),e2)
    elif form==11: s='(void)(%s);'%e
    return SIG%i+'  '+s+'\n  return v;\n}\n'
open(out,'w').write(PRE+'\n'.join(body(i) for i in range(n)))
