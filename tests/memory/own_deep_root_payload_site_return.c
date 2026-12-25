// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 (C2, payloads) at depth 1 (S14, Commit Q; question 1208): a fresh record handed back at a `return` beside a shelf whose first node is open, its own record still in it: the payload row at the root passes
// Registered from record 0073 item 17 and the S14 plan, before any run on a build with the row at depth 1; verifies in both modes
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

struct record *give_fresh(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) {
    abort();
  }
  r->id = 1;
  struct record *x = (struct record *)malloc(sizeof(struct record));
  if (x == NULL) {
    abort();
  }
  x->id = 2;
  return x;
}
