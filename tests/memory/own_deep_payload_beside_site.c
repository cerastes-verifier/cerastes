// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 (C2, payloads): a fresh record handed over by a block site beside a shelf with two open entries, at a call and at a `return`: the payload rows of the nested level pass
// Pre-registered from record 0073 item 17 (S13), before any run; verifies in both modes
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

void take_fresh(struct shelf *s)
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
  struct record *x = (struct record *)malloc(sizeof(struct record));
  if (x == NULL) {
    abort();
  }
  x->id = 2;
  take(s, x);
  free(x);
}

struct record *give_fresh(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(out, cerastes_owns_block(s) && cerastes_owns_block(out))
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
  struct record *x = (struct record *)malloc(sizeof(struct record));
  if (x == NULL) {
    abort();
  }
  x->id = 2;
  return x;
}
