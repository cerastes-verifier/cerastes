// expect: error null-dereference @ L53
// mode: c23, c++20
// twin: tests/memory/fnptr_node_bodiless.c
// Pins: record 0076 item 9 (D5): in a file with a function without a body (its contract says nothing), a node's callback is still not known to be non-null
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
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
  n->cb = handler;
  s->head = n;
}

void pass(void)
{
  fire(NULL);
}

int run_head(struct stack *s, int x)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h == NULL) {
    return x;
  }
  return h->cb(x);  // <- here
}
