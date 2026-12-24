// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/own_deep_call_site_beside.c
// Pins: 0073 item 17 (C2) at a call: `both(s, m)` with `m` the second node of the list of `s`: `both` would get it twice; the separation row of the second level
// Pre-registered from record 0073 item 17 (S13), before any run; 1 error(s): `permission` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  (void)s;
  (void)n;
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *h = s->head;
  struct node *m = h->next;
  if (m == NULL) {
    abort();
  }
  m->value = 1;
  both(s, m);  // <- here
}
