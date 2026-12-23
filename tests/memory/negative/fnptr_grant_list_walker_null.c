// expect: error null-dereference @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_grant_list_walker.c
// Pins: G1: the accepted walker call still owes its non-null row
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

typedef int walker_t(struct stack *s);

walker_t *get_walker(void)
    CERASTES_ENSURES(true);

static int handler(int x)
{
  walker_t *w = get_walker();
  (void)x;
  return w(NULL);  // <- here
}

void arm(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  if (h != NULL) {
    h->cb = handler;
  }
}
