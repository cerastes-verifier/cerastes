#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct rec { int id; int k; };
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct rec *rec; int value; };
// OK a payload of the second node
int k1a(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return 0; }
  n->next->rec->id = 4;
  CERASTES_CHECK(n->next->rec->id == 4);
  return n->next->rec->id;
}
// W the payload freed and kept
void k1b(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return; }
  free(n->next->rec);
}
// OK the payload freed and nulled
void k1c(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL) { return; }
  free(n->next->rec); n->next->rec = NULL;
}
// W the payload shared by two nodes
void k1d(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->rec == NULL || n->rec != NULL) { return; }
  n->rec = n->next->rec;
}
// W the node freed with its payload lost
void k1e(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL || n->next->next != NULL) { return; }
  free(n->next); n->next = NULL;
}
// W a payload that may be null
int k1f(struct item *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  return n->next->rec->id;
}
