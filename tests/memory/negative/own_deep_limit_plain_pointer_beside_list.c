// expect: error lifetime @ L33
// mode: c23, c++20
// twin: tests/memory/own_deep_call_gives_back.c
// Pins: 0073 item 17, LISTED LIMIT: `peek(s, m)` passes the open second node as a plain pointer beside the list that holds it: the hand-over closes `m` into the list, so the use of the pointer value `m` is reported as a use after the object may have ended
// Pinned from probe ptr_use_open (S13), registered before any run of this file: 1 error(s): `lifetime` at the marked line
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void peek(struct stack *s, struct node *m)
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
}

void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
    m->value = 1;
  }
  peek(s, m);  // <- here
}
