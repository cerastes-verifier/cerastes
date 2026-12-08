// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_unfold_do_once.c
// Pins: 0071 item 6 (the do-once exception, Audit B SF2): the `unfold` inside `do { } while (0)` is accepted (no refusal, no `permission` error at the store) and the `check` after it fails for its own reason (the `break` path stores nothing): one `check` error
// Pre-registered from record 0071 item 6 (Audit B, SF2), before any run; one error: `check` at the `check`
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void node_do_once(struct node *n, int c)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  do {
    if (c) {
      break;
    }
    n->value = 1;
  } while (0);
  CERASTES_CHECK(n->value == 1);  // <- here
}
