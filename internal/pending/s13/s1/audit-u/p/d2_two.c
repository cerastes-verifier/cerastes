#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK? a held and a not held variable in one switch
int d2b(struct node *n) CERASTES_REQUIRES(L(n)) {
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) { abort(); }
  m->next = NULL; m->value = 1;
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  while (n != NULL) {
    switch (n->value == 1 ? m->value : 0) { case 1: c = 1; break; default: c = 0; break; }
    struct node *next = n->next; free(n); n = next;
  }
  free(m);
  return c;
}
