#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

struct other { CERASTES_OWNING struct node *next; int value; int extra; };
// W a cast between two structures
int h7a(struct other *o) CERASTES_REQUIRES(cerastes_owns_block(o) && o->next != NULL) CERASTES_ENSURES(r, cerastes_owns_block(o)) {
  return ((struct node *)o)->next->value;
}
