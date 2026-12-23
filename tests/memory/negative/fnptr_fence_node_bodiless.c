// expect: rejected cerastes-function_pointer_recursion @ L36
// mode: c23, c++20
// twin: tests/memory/fnptr_node_bodiless.c
// Pins: record 0076 items 7, 8 and 9 (D5): a function without a body whose signature reaches a list node's callback, called by an implementer: refused until the walk goes by what the contract grants
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int (*cb)(int);
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void fire(struct stack *s) CERASTES_ENSURES(true);

static int handler(int x)
{
  fire(NULL);
  return x;
}

void push(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->cb = handler;  // <- here
  s->head = n;
}
