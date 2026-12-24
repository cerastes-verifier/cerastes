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

// OK? a holder that is a local object
int h4a(void) {
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) { abort(); }
  h->next = NULL; h->value = 1;
  struct stack s;
  s.head = h;
  int v = s.head->value;
  nodes_touch(h);
  v = s.head->value;
  free(h);
  return v;
}
