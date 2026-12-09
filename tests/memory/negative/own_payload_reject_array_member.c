// expect: rejected cerastes-unsupported_annotation @ L16
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 as amended (the owner's answer, M4.5f5 session 3: "Refuse both, M8") and "Not built" (home M8): a payload structure with an array member of scalars (`struct rec { int id; int v[3]; }`): the node `n`'s payload `p` is no payload (a payload is one integer type or a plain structure of scalars, no array, no structure by value): refused at the payload member; Audit P issue 2 (the form had no test while it was accepted)
// Pre-registered from record 0073 item 1 as amended and Audit P issue 2 (probe pp/a4.c: mk, dispose), one rejection at the member `p` (UNSURE: the line is the payload member rather than the link `next`, and the tag: the first run after the encoder's fix decides), before any run
#include <cerastes.h>
#include <stdlib.h>

struct rec {
  int id;
  int v[3];
};

struct n {
  CERASTES_OWNING struct n *next;
  CERASTES_OWNING struct rec *p;  // <- here
};

struct n *mk(struct n *rest)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct n *a = (struct n *)malloc(sizeof(struct n));
  if (a == NULL) {
    abort();
  }
  struct rec *q = (struct rec *)malloc(sizeof(struct rec));
  if (q == NULL) {
    abort();
  }
  q->id = 1;
  q->v[0] = 0;
  q->v[1] = 0;
  q->v[2] = 0;
  a->next = rest;
  a->p = q;
  return a;
}

void dispose(struct n *a)
    CERASTES_REQUIRES(a == NULL || cerastes_owns_block(a))
{
  if (a != NULL) {
    struct n *nx = a->next;
    struct rec *q = a->p;
    free(q);
    free(a);
    dispose(nx);
  }
}
