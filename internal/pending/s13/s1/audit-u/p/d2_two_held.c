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

// OK two held variables
int d2c(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && L(m)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && L(m) && 0 <= c && c <= 1)
  CERASTES_DECREASES(L(n))
  while (n != NULL) {
    if (m != NULL) {
      switch (n->value == 1 ? m->value : 0) { case 1: c = 1; break; default: c = 0; break; }
    }
    struct node *next = n->next; free(n); n = next;
  }
  nodes_dispose(m);
  return c;
}
// OK the outer loop holds m, the inner n; the switch in the inner opens n, m not
int d2d(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && L(m)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && L(m) && 0 <= c && c <= 1)
  CERASTES_DECREASES(L(m))
  while (m != NULL) {
    CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
    while (n != NULL) {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      struct node *next = n->next; free(n); n = next;
    }
    struct node *q = m->next; free(m); m = q;
  }
  return c;
}
