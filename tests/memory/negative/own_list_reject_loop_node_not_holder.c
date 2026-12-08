// expect: rejected cerastes-unsupported_statement @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_header.c
// Pins: 0071 items 6, 8 and 11 (home M8): an ordinary-looking loop whose body dereferences a node pointer (`n->value = i`) gets the inserted `unfold`, so it holds an `unfold` and is a predicate loop; `n` is used in it and is not the argument of an instance of its invariants (no holder): `unsupported_statement` at the loop
// Pre-registered from record 0071 items 6 and 11, before any run; one rejection: `unsupported_statement` at the `while` line (UNSURE: the Part B inserted unfold counts for `stmt_holds_fold` in the loop's body as the record says)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_fill(struct node *n, int k)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL && 0 <= k && k <= 100)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {  // <- here
    n->value = i;
    i++;
  }
}
