// fixture of the lint rule for the guarded `unfold` before a return's rows (record 0071 item 6, question 1421): a block site over no node first, then two over nodes (a tree and the result)
#include <cerastes.h>
#include <stdlib.h>

struct pair {
  int value;
  CERASTES_OWNING struct pair *left;
  CERASTES_OWNING struct pair *right;
};

void look(struct pair *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
}

struct pair *through(int *buf, struct pair *a, struct pair *b)
    CERASTES_REQUIRES(cerastes_owns_block(buf))
    CERASTES_REQUIRES(a != NULL && cerastes_owns_block(a))
    CERASTES_REQUIRES(b != NULL && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(buf))
    CERASTES_ENSURES(a != NULL && cerastes_owns_block(a))
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  look(a);
  look(b);
  return b;
}
