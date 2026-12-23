// expect: error null-dereference @ L74
// mode: c23, c++20
// twin: tests/memory/fnptr_node_payload.c
// Pins: record 0076 item 9 (D5): a payload's callback may be null
// Pre-registered from record 0076 item 9 before the run of M4.7 session 4; checked against it
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int fn_t(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  fn_t *cb;
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct ops *ops;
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
  struct ops *o = (struct ops *)malloc(sizeof(struct ops));
  if (o == NULL) {
    abort();
  }
  o->cb = inc;
  o->id = 0;
  n->next = s->head;
  n->ops = o;
  s->head = n;
}

int run_head(struct stack *s, int x)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(r, cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h == NULL) {
    return x;
  }
  struct ops *o = h->ops;
  if (o == NULL) {
    return x;
  }
  return o->cb(x);  // <- here
}
