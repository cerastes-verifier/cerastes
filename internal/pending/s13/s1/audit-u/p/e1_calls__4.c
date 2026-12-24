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
// OK push on the holder's list, then the chain
void e1i(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  s->head = nodes_push(s->head, 3);
  s->head->value = 4;
  if (s->head->next != NULL) { s->head->next->value = 5; }
  s->head = nodes_push(s->head, 3);
}
// W the list pushed on is lost
void e1j(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { s->head->value = 4; }
  s->head = nodes_push(NULL, 3);
}
