// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L36
// mode: c23, c++20
// twin: tests/memory/own_list_loop_dispose.c
// Pins: 0071 'Not built' (home M8: a written site of an invariant) after Part C re-points the refusal that named Part C: `cerastes_owns_block(v)` over a list node in a loop invariant (the node and the list its `next` owns), and over a list holder (`s`): `unsupported_annotation` at the clause
// Pre-registered from record 0071 item 5 and 'Not built', before any run; two rejections: `unsupported_annotation` at each invariant clause
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void node_touch(struct node *n, int k)
    CERASTES_REQUIRES(cerastes_owns_block(n) && 0 <= k && k <= 10)
    CERASTES_ENSURES(cerastes_owns_block(n))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns_block(n) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}

void stack_touch(struct stack *s, int k)
    CERASTES_REQUIRES(cerastes_owns_block(s) && 0 <= k && k <= 10)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns_block(s) && 0 <= i && i <= k)  // <- here
  CERASTES_DECREASES(k - i)
  while (i < k) {
    i++;
  }
}
