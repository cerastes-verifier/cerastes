// expect: error lifetime @ L40
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_beside_site.c
// Pins: 0073 item 17, LISTED LIMIT (older than S13, question 1208): `take(s, r)` with `r` the record of the list's FIRST node: the fold of that node takes the record, and the call reports `r` as ended (the text is misleading; this is the form with no second node open, which has no payload row at the root (with one open it has one: own_deep_payload_root_also_site_call.c); the handed-back form `return r` fails inside Silicon and cannot be a test)
// Pinned as the frozen base behaves (76b9c7b7ae, probe of 2026-12-24): one error, `lifetime` at the call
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
