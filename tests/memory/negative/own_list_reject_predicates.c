// expect: rejected cerastes-predicate @ L19
// expect: rejected cerastes-predicate @ L24
// mode: c23, c++20
// twin: tests/memory/own_list_create_release.c
// Pins: 0071 item 3: a user's predicate whose block atom is over a structure that holds a list (`struct stack`) or over a list node (`struct node`): refused as today, tag `predicate` at the predicate (0069 item 1)
// Pre-registered from record 0071 item 3, before any run; two rejections, one per predicate, tag `predicate` at the predicate's head
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

CERASTES_PREDICATE bool stack_p(struct stack *s)  // <- here
{
  return cerastes_owns_block(s);
}

CERASTES_PREDICATE bool node_p(struct node *n)  // <- here
{
  return cerastes_owns_block(n);
}

void use_both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(stack_p(s) && node_p(n))
{
  (void)s;
  (void)n;
}
