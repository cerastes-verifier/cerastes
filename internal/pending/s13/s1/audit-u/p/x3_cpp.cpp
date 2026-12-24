#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK C++ spellings
int x3a(node *n) CERASTES_REQUIRES(L(n) && n != nullptr) CERASTES_ENSURES(r, L(n)) {
  if (n->next == nullptr) { return 0; }
  auto *m = n->next;
  n->next->value = 4;
  CERASTES_CHECK(m->value == 4);
  return static_cast<const node *>(n->next)->value;
}
