#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a switch opens the held variable, `continue` closes it
int d1a(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: free(n); n = next; continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// W the node is lost on one case
int d1b(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: n = next; continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// W no progress on one case
int d1c(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    struct node *next = n->next;
    switch (n->value) {
      case 0: continue;
      case 1: c = 1; break;
      default: break;
    }
    free(n); n = next;
  }
  return c;
}
// OK return out of a switch over a chain
struct node *d1d(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      switch (n->next->value) {
        case 3: return n;
        default: break;
      }
    }
    struct node *next = n->next;
    free(n); n = next;
  }
  return NULL;
}
// W return of the second, the first lost
struct node *d1e(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) {
  CERASTES_INVARIANT(L(n))
  while (n != NULL) {
    if (n->next != NULL) {
      switch (n->next->value) {
        case 3: return n->next;
        default: break;
      }
    }
    struct node *next = n->next;
    free(n); n = next;
  }
  return NULL;
}
// OK do-while(0) in the loop
int d1f(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    do {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      if (n->next != NULL && n->next->value == 2) { c = 0; }
    } while (0);
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
// W a null link in a switch in the loop
int d1g(struct node *n) CERASTES_REQUIRES(L(n)) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->next->value) { case 1: c = 1; break; default: c = 0; break; }
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
