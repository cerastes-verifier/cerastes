// expect: error leak @ L22
// mode: c23, c++20
// twin: tests/memory/own_list_null_spellings.c
// Pins: 0071 item 5: with the null constant spelled `0` the clause is still the list instance, so the dropped list is a `leak` and not a rejection
// Pre-registered from record 0071 item 5, before any run; one error: `leak` at the closing brace
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void list_drop_zero(struct node *n)
    CERASTES_REQUIRES(n == 0 || cerastes_owns_block(n))
{
  (void)n;
}  // <- here
