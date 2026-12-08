// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_written.c
// Pins: 0071 item 9: a written `CERASTES_UNFOLD(cerastes_owns_block(n))` of a pointer the function holds no list for: one `permission` ("unfolds the list `n` owns, which this function does not hold"), the row of record 0069 item 6
// Pre-registered from record 0071 item 9, before any run; one error: `permission` at the `unfold`; UNSURE whether the contract's `n != NULL` or the `unfold` of a possibly aliased pointer (S58 (d)) brings another row
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_open(struct node *n)
    CERASTES_REQUIRES(cerastes_live(n))
{
  CERASTES_UNFOLD(cerastes_owns_block(n));  // <- here
}
