// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1: a contract without an atom on a function that takes a list's holder gives no node's cell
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
