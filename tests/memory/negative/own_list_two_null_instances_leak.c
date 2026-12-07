// expect: error leak @ L23
// mode: c23, c++20
// twin: tests/memory/own_list_two_null_instances.c
// Pins: 0071 item 12: only one of the two empty stacks is freed: the other block's token is still held at the end (the null exemption hides no token)
// Pre-registered from record 0071 item 12, before any run; one error: `leak` at the closing brace (the token of `b`'s block)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stacks_release_one_of_two(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head == NULL && b->head == NULL)
{
  (void)b;
  free(a);
}  // <- here
