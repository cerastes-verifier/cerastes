// expect: error lifetime @ L28
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13 and 'Not built' (home M8, a listed limit pinned as it behaves): D6 for a holder with TWO link leaves that is not itself a node (`struct pair`, two owning links to a list): the loop loads `p->a`: no place, `lifetime` at the read, a false alarm that fails closed
// Pre-registered from record 0073 item 13 and 'Not built', after the first run showed the tree form (own_tree_loop_ordinary_two_link_leaves.c) is refused by the reader first; one error (UNSURE: the category and the line, the read)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct pair {
  CERASTES_OWNING struct node *a;
  CERASTES_OWNING struct node *b;
};

int pair_count_empty(struct pair *p, int k)
    CERASTES_REQUIRES(cerastes_owns_block(p) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(p) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (p->a == NULL) {  // <- here
      total++;
    }
    i++;
  }
  return total;
}
