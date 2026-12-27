// expect: error lifetime @ L31
// mode: c23, c++20
// twin: tests/memory/const_obj_local_beside_list.c
// Pins: a callee keeps a share of an element of a frozen array held beside an owned list: the array's exit at the const share fails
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

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

void use(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(nodes(n))
{
  const int a[3] = {1, 2, 3};
  CERASTES_UNFOLD(nodes(n));
  CERASTES_FOLD(nodes(n));
  keep(&a[1]);
  return;  // <- here
}
