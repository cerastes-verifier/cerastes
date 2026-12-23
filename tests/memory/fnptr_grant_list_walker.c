// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: G1 (Audit P1's S1): a node's callback calls, through a plain function type that takes the list's holder, a walker of another unit: the type grants nothing, so nothing that meets it can read the list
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
    CERASTES_ENSURES(r, r != NULL);

static int handler(int x)
{
  walker_t *w = get_walker();
  (void)x;
  return w(NULL);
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
