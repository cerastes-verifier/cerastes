#include "common.h"
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct box { CERASTES_OWNING struct tree *t; CERASTES_OWNING struct node *n; };
#define RQ(s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
int ghosts(struct stack *s) RQ(s)
{ CERASTES_GHOST(int g = s->head->value); CERASTES_GHOST(int h = s->head->value); CERASTES_CHECK(g == h); CERASTES_CHECK(s->head->value == s->head->value + 0); return 0; }
int discard(struct stack *s) RQ(s)
{ (void)(s->head->value + 0); (void)(s->head->value + 0); (void)(s->head->next == NULL); return s->head->value; }
int discard_node(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n) && n != NULL && n->next != NULL) CERASTES_ENSURES(r, cerastes_owns_block(n))
{ (void)(n->next->value + 0); (void)(n->next->value + 0); (void)(n->next->next == NULL); (void)(n->next == NULL);  return n->next->value; }
int two(struct stack *s, struct stack *t) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && s->head != NULL && t->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(t))
{ s->head->value = t->head->value; s->head->value = t->head->next == NULL ? s->head->value : t->head->next->value; return 0; }
int mix(struct stack *s, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n) && n != NULL && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(n))
{ n->value = s->head->value; if (n->next != NULL && s->head->next != NULL) { n->next->value = s->head->next->value; s->head->next->value = n->next->next == NULL ? 0 : n->next->next->value; } return 0; }
int boxes(struct box *b) CERASTES_REQUIRES(cerastes_owns_block(b) && b->t != NULL && b->n != NULL) CERASTES_ENSURES(r, cerastes_owns_block(b))
{ b->t->value = b->n->value; if (b->t->left != NULL && b->t->left->right != NULL && b->n->next != NULL) b->t->left->right->value = b->n->next->value; return b->t->right == NULL ? 0 : b->t->right->value; }
