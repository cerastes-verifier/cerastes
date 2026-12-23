// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_list_holder.c
// Pins: G1: the implementer is still checked
// Pre-registered from briefings/grants.md (G1 to G5) and edg-backend-c-report-3 before the runs of M4.7 session 4; checked against them
#include <cerastes.h>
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
  CERASTES_CHECK(x == 0);  // <- here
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
