#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W behind a flag that can be true
int c1l(struct stack *s, bool have) CERASTES_REQUIRES(!have || cerastes_owns_block(s)) CERASTES_ENSURES(r, true) {
  return have ? s->head->value : 0;
}
