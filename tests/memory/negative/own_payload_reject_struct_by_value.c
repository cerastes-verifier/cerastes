// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 as amended (the owner's answer, "Refuse both, M8") and "Not built" (home M8): a payload structure that holds a plain structure BY VALUE (`struct rec { struct in x; int id; }`): refused at the payload member `p`; Audit P issue 2
// Pre-registered from record 0073 item 1 as amended and Audit P issue 2 (probe pp/a5.c), one rejection at the member `p` (UNSURE: as own_payload_reject_array_member.c), before any run
#include <cerastes.h>
#include <stdlib.h>

struct in {
  int a;
  int b;
};

struct rec {
  struct in x;
  int id;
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
  q->x.a = 0;
  q->x.b = 0;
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
