// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/own_deep_root_payload_site_call.c
// Pins: 0073 item 17 (C2, payloads) at depth 1 (S14, Commit Q; question 1208): `take(s, r)` with `r` the record of the list's FIRST node, no second node open: the payload's separation row stands before the fold of the root node at every depth, so `take` would get the record twice (with a second node open: own_deep_payload_root_also_site_call.c)
// Turned from `lifetime` (the row stood only from depth 2: the fold of the node took the record and the call reported `r` as ended) on the owner's word (2026-12-24, question 1415); the `return` form: own_deep_root_payload_site_return.c
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
};

struct shelf {
  CERASTES_OWNING struct entry *entries;
};

void take(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{
  (void)s;
  (void)r;
}

void take_first(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) {
    abort();
  }
  r->id = 1;
  take(s, r);  // <- here
}
