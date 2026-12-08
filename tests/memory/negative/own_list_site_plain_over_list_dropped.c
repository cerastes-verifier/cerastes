// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_site_plain_over_list.c
// Pins: 0071 items 4, 5 and 12 (the must-fail twin of own_list_site_plain_over_list.c, invariant 2): a plain `cerastes_owns_block(s)` site over a list holder taken in a `requires` and NOT handed back (no `ensures`): the holder's block and the list under it are held at the function's end: `leak` at the closing brace
// Pre-registered: record 0071 items 4, 5 and 12, before any run; one error: `leak` at the function's closing brace (UNSURE: the line and that one leak is reported for the block and the list closure together)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void site_holder_plain(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  (void)s;
}  // <- here
