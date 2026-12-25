// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 17 (C2, payloads) at depth 1, at a call (S14, Commit Q; question 1208): beside a shelf whose first node is open, a fresh record, the node's own record taken out first, and a fresh `int` beside the node's `int` payload are handed over: the payload rows at the root pass
// Registered from record 0073 item 17 and the S14 plan; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  CERASTES_OWNING int *tag;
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

void take_tag(struct shelf *s, int *t)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t))
{
  (void)s;
  (void)t;
}

void take_fresh(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  if (h->rec == NULL) {
    abort();
  }
  h->rec->id = 4;
  struct record *x = (struct record *)malloc(sizeof(struct record));
  if (x == NULL) {
    abort();
  }
  x->id = 2;
  take(s, x);
  free(x);
}

void take_out(struct shelf *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) {
    abort();
  }
  h->rec = NULL;
  take(s, r);
  free(r);
}

void take_beside_tag(struct shelf *s, int *t)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(t) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(t))
{
  struct entry *h = s->entries;
  if (h->tag == NULL) {
    abort();
  }
  *h->tag = 3;
  take_tag(s, t);
}
