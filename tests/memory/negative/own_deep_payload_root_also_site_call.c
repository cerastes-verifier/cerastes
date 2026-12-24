// expect: error permission @ L48
// mode: c23, c++20
// twin: tests/memory/own_deep_payload_beside_site.c
// Pins: 0073 item 17 (C2, payloads) at the root, at a call: `take(s, x)` with `x` the record of the list's FIRST node while the second node is open: `take` would get the record twice; the payload's separation row before the root's fold
// Registered from audit F (S13), before any run of this program on a build with the row at the root; 1 error(s): `permission` at the marked line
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

void take_first_beside_second(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  struct entry *m = h->next;
  if (m == NULL) {
    abort();
  }
  struct record *r = m->rec;
  if (r == NULL) {
    abort();
  }
  r->id = 1;
  struct record *x = h->rec;
  if (x == NULL) {
    abort();
  }
  take(s, x);  // <- here
}
