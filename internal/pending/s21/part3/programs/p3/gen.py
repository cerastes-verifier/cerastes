# probes for record 0087 item 4; writes p3/<name>.c
import os
D=os.path.dirname(os.path.abspath(__file__))
HEAD='''#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
'''
LOOP='''  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
%s  CERASTES_DECREASES(3 - i)
  while (i < 3) {
%s    i = i + 1;
  }
'''
def inv(*es): return ''.join('  CERASTES_INVARIANT(%s)\n' % e for e in es)
def one(body, invs, decl='', tail=None, pre='', head=HEAD, pv=True):
    t = tail if tail is not None else '  if (v != NULL) {\n    free(v->data);\n    free(v);\n  }\n'
    return head + pre + '''
int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
''' + ('  struct buf **pv = &v;\n' if pv else '') + decl + LOOP % (invs, body) + t + '  return 0;\n}\n'
VD = 'v == NULL || v->data == NULL || cerastes_owns_block(v->data)'
REPL = '''    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      v->n = i;
    }
'''
P = {}
P['held_ok'] = one(REPL, inv(VD))
P['held_leak'] = one(REPL.replace('      free(v->data);\n', ''), inv(VD))
P['held_unset'] = one(REPL.replace('      v->data = (int *)malloc(sizeof(int));\n', ''), inv(VD))
P['held_dfree'] = one(REPL.replace('      free(v->data);\n', '      free(v->data);\n      free(v->data);\n'), inv(VD))
P['calloc_to_malloc'] = one(REPL.replace('      v->data = (int *)malloc(sizeof(int));\n      v->n = i;\n', '      v->data = NULL;\n'), inv(VD))
P['freed_before'] = one(REPL, inv(VD), decl='  free(v);\n  v = NULL;\n')
P['dangling_before'] = one(REPL, inv(VD), decl='  free(v);\n')
P['twice'] = one(REPL, inv(VD, VD))
P['twice_plain'] = one(REPL.replace('*pv =', 'v ='), inv(VD, VD), pv=False)
P['alias_spelling'] = one(REPL, inv('v == NULL || *pv == NULL || (*pv)->data == NULL || cerastes_owns_block((*pv)->data)'))
CALLEE = '''
static void bump(struct buf **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp))
{
}
'''
P['callee_pv'] = one('''    bump(pv);
    if (v != NULL) {
      free(v->data);
      v->data = (int *)malloc(sizeof(int));
    }
''', inv(VD), pre=CALLEE)
P['callee_pv_dfree'] = one('''    bump(pv);
    if (v != NULL) {
      free(v->data);
    }
''', inv(VD), pre=CALLEE)
TWO_OK = '''    if (v != NULL) {
      free(v->data);
      v->data = NULL;
    }
    if (w != NULL) {
      free(w->data);
      w->data = NULL;
    }
    if (*pv != NULL) {
      free(*pv);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (*pv != NULL) {
      (*pv)->data = (int *)malloc(sizeof(int));
      (*pv)->n = i;
    }
'''
def two(body, tail):
    return HEAD + '''
int f(int c)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  struct buf *w CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (w == NULL) {
    free(v);
    return 0;
  }
  struct buf **pv = &v;
  if (c) {
    pv = &w;
  }
''' + LOOP % (inv(VD, VD.replace('v', 'w')), body) + tail + '  return 0;\n}\n'
T2 = '  if (v != NULL) {\n    free(v->data);\n    free(v);\n  }\n  if (w != NULL) {\n    free(w->data);\n    free(w);\n  }\n'
P['two_owners_ok'] = two(TWO_OK, T2)
P['two_owners_leak'] = two(TWO_OK, T2.replace('    free(w->data);\n', ''))
AB = '''#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int *b CERASTES_OWNING;
};
'''
TAIL_AB = '  if (v != NULL) {\n    free(v->data);\n    free(v->b);\n    free(v);\n  }\n'
ONE_A = '''    if (v != NULL) {
      free(v->data);
      v->data = (int *)malloc(sizeof(int));
    }
'''
B_TOO = ONE_A.replace('      free(v->data);\n', '      free(v->data);\n      free(v->b);\n      v->b = NULL;\n')
P['two_members_one'] = one(ONE_A, inv(VD), head=AB, tail=TAIL_AB)
P['two_members_other_freed'] = one(B_TOO, inv(VD), head=AB, tail=TAIL_AB)
P['two_members_other_freed_plain'] = one(B_TOO, inv(VD), head=AB, tail=TAIL_AB, pv=False)
P['two_members_both'] = one(B_TOO, inv(VD, VD.replace('->data', '->b')), head=AB, tail=TAIL_AB)
NEST = '''#include <cerastes.h>
#include <stdlib.h>

struct leaf {
  int *x CERASTES_OWNING;
  int k;
};

struct buf {
  struct leaf *data CERASTES_OWNING;
  int n;
};
'''
TAIL_N = '  if (v != NULL) {\n    if (v->data != NULL) {\n      free(v->data->x);\n    }\n    free(v->data);\n    free(v);\n  }\n'
SET = '''  v->data = (struct leaf *)calloc(1, sizeof(struct leaf));
'''
USE = '''    if (v != NULL && v->data != NULL) {
      v->data->k = i;
    }
'''
FREEX = '''    if (v != NULL && v->data != NULL) {
      free(v->data->x);
      v->data->x = (int *)malloc(sizeof(int));
    }
'''
RD = '  if (v->data != NULL) {\n    v->data->k = 7;\n  }\n'
P['nested_use'] = one(USE, inv(VD), head=NEST, decl=SET, tail=TAIL_N)
P['nested_free_x'] = one(FREEX, inv(VD), head=NEST, decl=SET, tail=TAIL_N)
P['nested_free_x_plain'] = one(FREEX, inv(VD), head=NEST, decl=SET, tail=TAIL_N, pv=False)
P['nested_replace'] = one('''    if (v != NULL) {
      if (v->data != NULL) {
        free(v->data->x);
      }
      free(v->data);
      v->data = (struct leaf *)calloc(1, sizeof(struct leaf));
    }
''', inv(VD), head=NEST, decl=SET, tail=TAIL_N)
for n, t in P.items():
    open(os.path.join(D, n + '.c'), 'w').write(t)
print(len(P))
