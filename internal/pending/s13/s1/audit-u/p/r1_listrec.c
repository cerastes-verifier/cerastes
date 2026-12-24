#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the recursion on the whole list, the chain written
void r1a(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(L(n)) {
  if (n != NULL && n->next != NULL) { n->next->value = 0; r1a(n); }
}
// W the same, only read
int r1b(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n != NULL && n->next != NULL) { v = n->next->value; r1b(n); }
  return v;
}
// W the first two swapped, then the recursion on the whole
void r1c(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL) {
    if (n->next != NULL) {
      struct node *m = n->next;
      n->next = n->next->next;
      m->next = n;
      r1c(m);
    } else { free(n); }
  }
}
// OK recursion on the rest after a chain was read
int r1d(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n)) {
  if (n == NULL) { return 0; }
  int v = n->next != NULL ? n->next->value : 0;
  r1d(n->next);
  return v;
}
// OK recursion on the third node
void r1e(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL) {
    if (n->next != NULL) {
      struct node *k = n->next->next;
      free(n->next); free(n);
      r1e(k);
    } else { free(n); }
  }
}
// W a cycle handed to the recursion
void r1f(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL && n->next != NULL && n->next->next == NULL) { n->next->next = n; r1f(n->next); }
}
// W the second node put in front of the first by a write, then the recursion on the second
void r1g(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL && n->next != NULL) {
    struct node *m = n->next;
    struct node *k = n->next->next;
    n->next = k; m->next = n; n->value = m->value;
    r1g(m);
  }
}
