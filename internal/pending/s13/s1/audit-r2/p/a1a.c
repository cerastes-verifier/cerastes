#include "common.h"
#define RQ(s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s))
int ghosts(struct stack *s) RQ(s)
{ CERASTES_GHOST(int g = s->head->value); CERASTES_GHOST(int h = s->head->value); CERASTES_CHECK(g == h); CERASTES_CHECK(s->head->value == s->head->value + 0); return 0; }
int discard(struct stack *s) RQ(s)
{ (void)(s->head->value + 0); (void)(s->head->value + 0); (void)(s->head->next == NULL); return s->head->value; }
int discard_node(struct node *n) CERASTES_REQUIRES(cerastes_owns_block(n) && n != NULL && n->next != NULL) CERASTES_ENSURES(r, cerastes_owns_block(n))
{ (void)(n->next->value + 0); (void)(n->next->value + 0); (void)(n->next->next == NULL); (void)(n->next == NULL);  return n->next->value; }
