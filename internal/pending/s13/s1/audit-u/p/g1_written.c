#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK written unfolds and folds around a chain
void g1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  CERASTES_UNFOLD(cerastes_owns_block(n));
  struct node *m = n->next;
  if (m != NULL) {
    CERASTES_UNFOLD(cerastes_owns_block(m));
    n->next->value = 1;
    CERASTES_CHECK(m->value == 1);
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  CERASTES_FOLD(cerastes_owns_block(n));
}
// OK a switch over a written open node
void g1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  CERASTES_UNFOLD(cerastes_owns_block(n));
  switch (n->value) { case 1: n->value = 2; break; default: break; }
  CERASTES_FOLD(cerastes_owns_block(n));
}
// OK an unset link behind a false flag, then a written unfold of another list (the read is never reached)
int g1e(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  if (have) { n->next = NULL; }
  int v = have && n->next != NULL ? n->next->value : 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  free(n);
  return v;
}
// OK the same with a chain of two and a written fold of a list whose first node is open
int g1f(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  if (have) { n->next = NULL; }
  o->value = 3;
  int v = have && n->next != NULL && n->next->next != NULL ? n->next->next->value : 0;
  CERASTES_FOLD(cerastes_owns_block(o));
  free(n);
  return v;
}
