// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 4 (home M8): a function without a body whose `ensures` is a block site over the result, a stack
// Pre-registered from record 0071 item 4, before any run; one rejection at the bodiless contract's clause; UNSURE: as own_list_reject_bodiless_requires.c
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *make_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r));  // <- here

void use_made(void)
{
  struct stack *s = make_stack();
  (void)s;
}
