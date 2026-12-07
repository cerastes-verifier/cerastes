// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 item 5: `NULL == n || cerastes_owns_block(n)` is not the spelling of the list instance (the guard must be `n == NULL`, as for a predicate's guard, 0070 item 1): it is a guarded block site covering a list leaf, refused as item 4's
// Pre-registered from record 0071 item 5, before any run; one rejection at the clause; UNSURE: today's reader may already refuse this spelling of a guarded site under another tag
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch(struct node *n)
    CERASTES_REQUIRES(NULL == n || cerastes_owns_block(n))  // <- here
{
  (void)n;
}
