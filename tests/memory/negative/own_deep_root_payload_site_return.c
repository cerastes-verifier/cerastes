// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/own_deep_root_payload_site_return.c
// Pins: 0073 item 17 (C2, payloads) at depth 1, at a `return` (S14, Commit Q; question 1208): the record of the list's FIRST node is handed back beside the shelf that still holds it, no second node open: the payload's separation row before the root's fold (before Commit Q the run ended in Silicon's own failure, exit 3)
// Registered from record 0073 item 17 and the S14 plan, before any run on a build with the row at depth 1; 1 error(s): `permission` at the marked line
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

struct record *give_first(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) {
    abort();
  }
  r->id = 1;
  return r;  // <- here
}
