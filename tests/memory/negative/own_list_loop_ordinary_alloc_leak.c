// expect: error leak @ L56
// mode: c23, c++20
// twin: tests/memory/own_list_loop_ordinary_alloc.c
// Pins: 0071 item 12 (Audit BL N5, Audit C SF2), the leak twin: the same ordinary allocating loop without the `free(p)`: the back edge's leak row sees the block of `p` (a plain `malloc` cell, no list instance anywhere in the loop): `leak` at the loop body's closing brace
// Pre-registered: record 0071 item 12 and Audit BL N5, before any run; one error: `leak` at the body's closing brace (the Audit C probe b3.c `alloc_loop_leak` reported it there, L69)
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

    i++;
  }  // <- here
}
