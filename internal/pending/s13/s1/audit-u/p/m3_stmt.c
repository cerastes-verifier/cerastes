#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void nodes_dispose(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL) { nodes_dispose(n->next); free(n); }
}

// OK chains in several declarators, a conditional statement, a comma
int m3a(struct node *n, bool c) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  int a = n->next->value, b = n->next->value;
  c ? (void)(n->next->value = 1) : (void)(n->next->value = 2);
  CERASTES_CHECK(n->next->value == (c ? 1 : 2));
  CERASTES_CHECK(a == b);
  return a == b;
}
// W
int m3b(struct node *n, bool c) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  c ? (void)(n->next->value = 1) : (void)(n->next->value = 2);
  CERASTES_CHECK(n->next->value == 1);
  return 0;
}
// W the variable moves on in one declaration
int m3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  int a = m == NULL ? 0 : n->next->next->value;
  nodes_dispose(n);
  return a;
}
