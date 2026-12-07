// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 items 5 and 12: `list_drop` takes a list instance (`n == NULL || cerastes_owns_block(n)`) and neither frees nor returns it
// Pre-registered from record 0071 items 5 and 12, before any run; one error: `leak` at the closing brace (a list of `struct node`, with no `ensures` to hand it back; Part A cannot free a list)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void list_drop(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}  // <- here
