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

// OK? a pointer to a local holder
int h5a(void) {
  struct node *h = (struct node *)malloc(sizeof(struct node));
  if (h == NULL) { abort(); }
  h->next = NULL; h->value = 1;
  struct stack s;
  struct stack *p = &s;
  p->head = h;
  nodes_touch(h);
  int v = p->head->value;
  free(p->head);
  return v;
}
