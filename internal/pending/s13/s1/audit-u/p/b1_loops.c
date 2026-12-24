#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W no progress, the chain is only written
void b1a(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) { if (n->next != NULL) { n->next->value = 0; } }
}
// W no progress, the chain is only read
void b1b(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n))
  while (n != NULL) { if (n->next != NULL) { c = n->next->value; } }
  (void)c;
}
// W the first two nodes are swapped for ever
void b1c(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      struct node *m = n->next;
      n->next = n->next->next;
      m->next = n;
      n = m;
    } else { free(n); n = NULL; }
  }
}
// OK two nodes a round
void b1d(struct node *n) CERASTES_REQUIRES(L(n)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next == NULL) { free(n); n = NULL; }
    else { struct node *r = n->next->next; free(n->next); free(n); n = r; }
  }
}
// OK drop a node, chain read first
void b1e(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) { c = n->next->value; }
    struct node *r = n->next; free(n); n = r;
  }
  (void)c;
}
