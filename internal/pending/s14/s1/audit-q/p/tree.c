#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct node { int value; CERASTES_OWNING struct node *left; CERASTES_OWNING struct node *right; CERASTES_OWNING struct record *rec; };
struct tree { CERASTES_OWNING struct node *root; };
void take(struct tree *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r)) {}
void ok(struct tree *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->root != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(x))
{
  struct node *h = s->root;
  if (h->rec == NULL) { abort(); }
  h->rec->id = 4;
  take(s, x);
}
struct record *bad(struct tree *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->root != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct node *h = s->root;
  struct record *r = h->rec;
  if (r == NULL) { abort(); }
  return r;  // T1
}
