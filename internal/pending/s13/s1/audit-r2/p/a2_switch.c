#include "common.h"
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
int sw(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
{ int r = 0; switch (s->head->value) { case 1: switch (s->head->next == NULL) { case 0: r = s->head->next->value; break; default: r = 2; } break; case 2: case 3: s->head->value = 5; default: r = s->head->value; } return r; }
int swn(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n) && n != NULL) CERASTES_ENSURES(r, cerastes_owns_block(n))
{ switch (n->value) { case 1: switch (n->value) { case 1: return 4; } case 4: if (n->next) return n->next->value; } switch (n->value) { default: ; } return 0; }
int swt(struct tree *t) CERASTES_REQUIRES(cerastes_owns_block(t) && t != NULL && t->left != NULL && t->right != NULL) CERASTES_ENSURES(r, cerastes_owns_block(t))
{ switch (t->left->value % 4 + t->right->value % 3) { case 0: return t->left->value; case 1: return t->right->value; } return 0; }
int eat(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(r, 0 <= r)
{ int c = 0;
  CERASTES_INVARIANT((n == NULL || cerastes_owns_block(n)) && 0 <= c && c <= 5) CERASTES_DECREASES(n == NULL || cerastes_owns_block(n))
  while (n != NULL) { struct node *k = n->next; switch (n->value) { case 0: c = 1; break; case 1: if (n->next != NULL) { switch (n->next->value) { case 3: c = 1; break; default: c = 2; } } break; default: c = 0; }
    struct node *d = n; n = k; free(d); }
  return c; }
