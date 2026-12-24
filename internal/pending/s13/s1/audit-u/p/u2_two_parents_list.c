#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct two { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
// W the second node of one list put below the first of the other
void u2a(struct two *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->a != NULL && s->b != NULL && s->a->next != NULL && s->b->next == NULL) { s->b->next = s->a->next; s->b->next->value = 3; }
}
// OK moved over
void u2b(struct two *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->a != NULL && s->b != NULL && s->a->next != NULL && s->b->next == NULL) { s->b->next = s->a->next; s->a->next = NULL; s->b->next->value = 3; }
}
