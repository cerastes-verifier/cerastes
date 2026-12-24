#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct other { int k; CERASTES_OWNING struct node *first; CERASTES_OWNING struct node *second; };
// OK two leaves of one holder
int h8a(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second == NULL) { return 0; }
  o->first->value = 1; o->second->value = 2;
  CERASTES_CHECK(o->first->value == 1);
  return o->first->value;
}
// W one leaf put in both
int h8b(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second != NULL) { return 0; }
  o->second = o->first; o->second->value = 2;
  return 0;
}
// OK the leaves swapped
int h8c(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->second == NULL) { return 0; }
  o->first->value = 1; o->second->value = 2;
  struct node *x = o->first; o->first = o->second; o->second = x;
  CERASTES_CHECK(o->first->value == 2);
  return 0;
}
// W a leaf freed, the other read
int h8d(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o)) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  if (o->first == NULL || o->first->next != NULL) { return 0; }
  free(o->first);
  return o->second->value;
}
