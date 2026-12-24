import os,sys,re
P=os.path.join(os.path.dirname(os.path.abspath(__file__)),'p')
PRE='''#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
'''
H={
'nodes_dispose':'void nodes_dispose(struct node *n) CERASTES_REQUIRES(L(n)) {\n  if (n != NULL) { nodes_dispose(n->next); free(n); }\n}\n',
'nodes_touch':'void nodes_touch(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(L(n)) {\n  if (n != NULL) { n->value = 0; }\n}\n',
'nodes_len':'int nodes_len(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n) && 0 <= r && r <= 1000) {\n  return n == NULL ? 0 : 1;\n}\n',
'nodes_push':'struct node *nodes_push(struct node *n, int v) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r) && r != NULL) {\n  struct node *m = (struct node *)malloc(sizeof(struct node));\n  if (m == NULL) { abort(); }\n  m->next = n; m->value = v; return m;\n}\n',
'tree_dispose':'void tree_dispose(struct tree *t) CERASTES_REQUIRES(L(t)) {\n  if (t != NULL) { tree_dispose(t->left); tree_dispose(t->right); free(t); }\n}\n',
'tree_touch':'void tree_touch(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {\n  if (t != NULL) { t->value = 0; }\n}\n',
'tree_map':'struct tree *tree_map(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(r)) {\n  return t;\n}\n',
}
def w(name,body,pre=PRE):
    hs=''.join(v for k,v in H.items() if re.search(r'\b'+k+r'\(',body))
    open(os.path.join(P,name),'w').write(pre+hs+body)
exec(open(sys.argv[1]).read())
