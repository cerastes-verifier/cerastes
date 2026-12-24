// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_second.c
// Pins: 0073 item 17, the nested payload liveness row: the callee keeps a part of the liveness of the second node's record
#include <cerastes.h>
#include <stdlib.h>

struct rec {
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *data;
};

void keep_live(struct rec *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}

void second_record(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL) {
    struct rec *d = m->data;
    if (d != NULL) {
      keep_live(d);
    }
  }
}  // <- here
