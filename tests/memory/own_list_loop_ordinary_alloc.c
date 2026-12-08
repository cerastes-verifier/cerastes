// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0071 item 12 (Audit BL N5, Audit C SF2): an ORDINARY loop that allocates and frees an `int` each iteration, in a program that declares a list predicate (the `struct node` with an owning `next`, `create_stack`, `stack_push`): the loop holds no instance, so it is not a predicate loop and keeps the plain loop encoding; the back edge carries the list row beside it and the leak row finds nothing open (the block is freed before `i++`)
// Pre-registered: record 0071 item 12 and Audit BL N5, before any run; verifies in both modes (UNSURE: none; it verified on the Audit C probe b3.c `alloc_loop_ok`)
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

void alloc_loop(int k)
    CERASTES_REQUIRES(k >= 0)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) {
    int *p = (int *)malloc(sizeof(int));
    if (p == NULL) {
      abort();
    }
    *p = i;
    free(p);
    i++;
  }
}
