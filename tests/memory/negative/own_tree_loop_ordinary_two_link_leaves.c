// expect: rejected cerastes-unsupported_statement @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_loads_head.c
// Pins: 0073 item 13 and 'Not built' (home M8, a listed limit pinned as it behaves): the loop loads `t->left` of a block site over a `struct tree` (a node with two link leaves): THIS FILE PINS THE READER'S LOOP REFUSAL, not a `lifetime`: a tree node's own link (a node of a cycle) makes the loop a predicate loop (the reader inserts an unfold before the load of `t->left`), refused at the loop keyword (`unsupported_statement`, M8) before any lowering; fail closed. The listed `lifetime` limit for a structure with two link leaves is pinned by own_list_loop_ordinary_two_link_leaves_pair.c (a `struct pair`, which is not a node)
// Pre-registered from record 0073 item 13 and 'Not built', before any run (as a `lifetime` error). Corrected after the first run (question 160, neighbouring category; the reason): a node of a tree is a holder the READER treats as an instance holder (it inserts an unfold before the load of `t->left`), so the loop is a predicate loop that uses `t` outside its invariant: refused at the loop keyword (`unsupported_statement`, M8) before any lowering; same limit, same fail-closed outcome, a different gate. The two-link-leaves `lifetime` pin proper is own_list_loop_ordinary_two_link_leaves_pair.c.
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int tree_count_empty(struct tree *t, int k)
    CERASTES_REQUIRES(cerastes_owns_block(t) && 0 <= k && k <= 100)
    CERASTES_ENSURES(r, cerastes_owns_block(t) && 0 <= r && r <= k)
{
  int i = 0;
  int total = 0;
  CERASTES_INVARIANT(0 <= i && i <= k && 0 <= total && total <= i)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    if (t->left == NULL) {  // <- here
      total++;
    }
    i++;
  }
  return total;
}
