#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK? the inner loop does not hold n
int d2a(struct node *n, int k) CERASTES_REQUIRES(L(n) && 0 <= k) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= k && 0 <= c && c <= 1)
    CERASTES_DECREASES(k - i)
    while (i < k) {
      switch (n->value) { case 1: c = 1; break; default: c = 0; break; }
      i = i + 1;
    }
    struct node *next = n->next; free(n); n = next;
  }
  return c;
}
