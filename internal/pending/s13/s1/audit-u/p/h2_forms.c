#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK spellings of one chain
int h2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if ((*n).next == NULL) { return 0; }
  (*n->next).value = 1; (*(*n).next).value = 3; n->next->value = 4;
  CERASTES_CHECK(n->next->value == 4);
  return n->next->value;
}
// W a null link behind sizeof is not read, the next one is
int h2c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int k = (int)sizeof(n->next->value);
  return k + (n->next->value > 0);
}
// W division by the value read through a chain
int h2d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return 100 / n->next->value;
}
// W overflow
int h2e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return n->next->value++;
}
// OK const views
int h2f(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  const struct node *c = n;
  struct node *const k = n;
  if (c->next == NULL) { return 0; }
  return c->next->value > k->next->value;
}
// OK parameter reassigned
int h2g(struct stack *s, struct stack *q) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(q)) CERASTES_ENSURES(r, cerastes_owns_block(s) && cerastes_owns_block(q)) {
  struct stack *p = s;
  if (p->head != NULL) { p->head->value = 1; }
  p = q;
  if (p->head != NULL) { p->head->value = 2; }
  if (s->head != NULL) { CERASTES_CHECK(s->head->value == 1); }
  return 0;
}
