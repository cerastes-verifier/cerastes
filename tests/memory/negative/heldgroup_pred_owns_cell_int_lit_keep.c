// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/heldgroup_pred_owns_cell_int_lit.c
// Pins: the callee keeps the owned cell: one `permission` error (returns without owning `*p`); a regression of this row to the text of before question 668 prints the group's give-back error as well, so the multiset check fails
// Pre-registered from record 0075 item 9 (Amended in S16) and table T-C1/T-C2 of S16, before any run of lane C's binary: permission at the marked line, that error alone
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *nodes_nil(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

void keep(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  (void)p;
}

void f(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 7)
{
  (void)"abc"[0];
  keep(p);
}  // <- here

int main(void)
{
  return 0;
}
