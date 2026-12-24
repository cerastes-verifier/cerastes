#include "common.h"
#define RQ(s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
int two(struct stack *s, struct stack *t) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && s->head != NULL && t->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(t))
{ s->head->value = t->head->value; s->head->value = t->head->next == NULL ? s->head->value : t->head->next->value; return 0; }
int mix(struct stack *s, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n) && n != NULL && s->head != NULL)
  CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(n))
{ n->value = s->head->value; if (n->next != NULL && s->head->next != NULL) { n->next->value = s->head->next->value; s->head->next->value = n->next->next == NULL ? 0 : n->next->next->value; } return 0; }
