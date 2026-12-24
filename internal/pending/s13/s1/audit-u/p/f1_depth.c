#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK three links
void f1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next != NULL) { n->next->next->next->value = 1; }
}
// OK a local in the middle, chains around it
void f1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL && m->next != NULL && n->next->next->next != NULL) { m->next->next->value = 1; n->next->value = 2; }
}
// W the third is cut off and lost after a deep open
void f1c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next != NULL) { n->next->next->next->value = 1; n->next->next = NULL; }
}
