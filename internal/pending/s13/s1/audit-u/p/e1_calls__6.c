#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
struct node *nodes_push(struct node *n, int v) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r) && r != NULL) {
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) { abort(); }
  m->next = n; m->value = v; return m;
}
// OK the opened holder handed to a call that takes the holder
void e1k_take(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) { s->head = nodes_push(s->head, 1); }
// W the open second node cut, then the holder handed over
void e1l(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; s->head->next = NULL; }
  e1k_take(s);
}
// W the open second node cut after the call
void e1m(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; }
  e1k_take(s);
  if (s->head != NULL) { s->head->next = NULL; }
}
