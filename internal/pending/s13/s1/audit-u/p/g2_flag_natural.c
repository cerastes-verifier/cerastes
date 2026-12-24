#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a second node linked only when `have`; read behind the same flag; then another list opened and closed by hand
int g2a(struct node *o, bool have) CERASTES_REQUIRES(L(o) && o != NULL) CERASTES_ENSURES(r, L(o)) {
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->value = 1;
  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) { abort(); }
    m->next = NULL; m->value = 2;
    n->next = m;
  }
  int v = have && n->next->value > 0;
  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
  if (have) { free(m); }
  free(n);
  return v;
}
