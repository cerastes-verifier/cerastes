// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/const_obj_local_beside_list.c
// Pins: a frozen array held beside an owned list keeps its values and no others across an unfold and a fold of the list
// Pre-registered from record 0078 item 2 (Part L), before any run of this file
#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  const int a[3] = {1, 2, 3};
  CERASTES_UNFOLD(nodes(n));
  CERASTES_FOLD(nodes(n));
  CERASTES_CHECK(a[2] == 4);  // <- here
  return a[0];
}
