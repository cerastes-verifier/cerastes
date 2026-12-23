// expect: rejected cerastes-function_pointer_recursion @ L38
// mode: c23, c++20
// twin: tests/memory/fnptr_node_bodiless.c
// Pins: record 0076 items 7, 8 and 9 (D5): the same through a function type whose parameter reaches a list node's callback, called by an implementer of that callback: refused until the walk goes by what the contract grants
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

typedef int walker_t(struct stack *s);

walker_t *g_w;

static int evil(int x)
{
  walker_t *w = g_w;
  if (w != NULL) {
    return w(NULL);
  }
  return x;
}

void arm(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h != NULL) {
    h->cb = evil;  // <- here
  }
}
