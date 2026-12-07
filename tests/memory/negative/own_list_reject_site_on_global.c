// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (home M8): `cerastes_owns_block(g)` over a global pointer to a stack
// Pre-registered from record 0071 item 4, before any run; one rejection at the atom
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *g_stack_ptr;

void touch(void)
    CERASTES_REQUIRES(cerastes_owns_block(g_stack_ptr))  // <- here
{
}
