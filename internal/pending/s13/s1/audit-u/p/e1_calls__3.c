#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void nodes_touch(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(L(n)) {
  if (n != NULL) { n->value = 0; }
}
int nodes_len(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n) && 0 <= r && r <= 1000) {
  return n == NULL ? 0 : 1;
}
// OK a chain read again after the call gave the list back
int e1g(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next != NULL) { struct node *m = n->next; m->value = 1; nodes_touch(m); v = n->next->value; }
  return v;
}
// OK two declarators, the chain before and after the call
int e1h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->next != NULL) CERASTES_ENSURES(r, L(n)) {
  int a = n->next->value;
  int b = nodes_len(n);
  return a > b;
}
