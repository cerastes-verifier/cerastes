#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a jump out after a chain was opened
int l1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next == NULL) { goto done; }
  v = n->next->value;
  if (v < 0) { goto done; }
  n->next->value = 0;
done:
  switch (n->value) { case 0: v = 1; break; default: break; }
  return v;
}
// W the second is lost on one path
int l1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next == NULL) { goto done; }
  v = n->next->value;
  if (v < 0) { n->next = NULL; goto done; }
  n->next->value = 0;
done:
  switch (n->value) { case 0: v = 1; break; default: break; }
  return v;
}
