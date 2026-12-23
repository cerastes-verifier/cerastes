// Source of list_pair.vpr(+.map) in this directory, as the lint fixture of ListPredicateTests (record 0071 item 14).
// Produced by: cd <a directory with this file> && build/cerastes verify list_pair.c --std=c++20 --keep-vpr   (the worktree build of M4.5f5 session 1 Part A2, 2026-12-08 ~20:00Z: the pair row is the guarded `a == null || a != b` and the second instance's null fold stands before its fold on demand, record 0073 item 6); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name; the .vpr was produced from that original.)
// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 4 (the pair row `a != b` per pair of list instances and the instances' block sites at a call and a return) and item 8: `stack_push_both` hands two stacks back with two non-null lists; `stack_push_both_twice` calls it twice, its `requires` saying both heads are not null, so the pair row holds at both calls
// Pre-registered from record 0071 item 4 and 8, before any run; verifies in both modes: two non-null lists are distinct by their two whole liveness cells
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void stack_push(struct stack *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->value = value;
  s->head = n;
}

void stack_push_both(struct stack *a, struct stack *b, int value)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b))
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
{
  stack_push(a, value);
  stack_push(b, value);
}

void stack_push_both_twice(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b))
{
  stack_push_both(a, b, 1);
  stack_push_both(a, b, 2);
}
