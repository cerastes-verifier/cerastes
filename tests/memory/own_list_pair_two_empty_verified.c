// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 6 (question 568), the list form: two empty stacks released by one call whose `requires` holds both sites and both `head == NULL`: two empty list instances at one hand-over verify (the pinned false alarm `own_list_pair_two_empty.c` and `own_list_call_stack_and_node_both_empty.c` of record 0071's listed limit are retired by this row)
// Pre-registered from record 0073 item 6 and the plan's F1, before any run; verifies in both modes (the callee frees both headers: no list is left)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

struct stack *create_stack(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->head == NULL)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) {
    abort();
  }
  s->head = NULL;
  return s;
}

void stacks_release_two(struct stack *a, struct stack *b)
    CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head == NULL && b->head == NULL)
{
  free(a);
  free(b);
}

int main(void)
{
  struct stack *a = create_stack();
  struct stack *b = create_stack();
  stacks_release_two(a, b);
  return 0;
}
