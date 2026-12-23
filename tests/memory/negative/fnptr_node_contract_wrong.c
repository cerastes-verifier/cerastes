// expect: error check @ L65
// mode: c23, c++20
// twin: tests/memory/fnptr_node_contract.c
// Pins: record 0076 item 9 (D5): a call of a node's callback gives the type's `ensures` and no more
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int nat_fn(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0);

static int keep(int x)
    CERASTES_REQUIRES(x >= 0)
    CERASTES_ENSURES(r, r >= 0)
{
  return x;
}

struct node {
  CERASTES_OWNING struct node *next;
  nat_fn *cb;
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

void push(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = s->head;
  n->cb = keep;
  s->head = n;
}

int run_head(struct stack *s, int x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && x >= 0)
    CERASTES_ENSURES(r, cerastes_owns_block(s) && r >= 0)
{
  struct node *h = s->head;
  if (h == NULL) {
    return x;
  }
  if (h->cb != NULL) {
    int r = h->cb(x);
    CERASTES_CHECK(r > 0);  // <- here
    return r;
  }
  return x;
}
