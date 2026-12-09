// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (two payloads of one node, two different blocks): `entry2` has a link and two owning `struct record *` members `a` and `b`; its predicate holds both clauses in member order; the fold on demand at the `return` of `entry2_push` runs both payloads' rows and, between the two payloads of ONE pointee type, the sibling row `a.a == null || a.a != a.b` (an assert consumes nothing: two members that shared a block would pass each one's rows), which holds here
// Pre-registered from record 0073 items 1, 2, 8 and S59 (p) (s59_p_two_payloads.vpr: verifies), before any run, before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry2 {
  CERASTES_OWNING struct entry2 *next;
  CERASTES_OWNING struct record *a;
  CERASTES_OWNING struct record *b;
  int key;
};

struct entry2 *entry2_push(struct entry2 *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry2 *e = (struct entry2 *)malloc(sizeof(struct entry2));
  if (e == NULL) {
    abort();
  }
  struct record *ra = (struct record *)malloc(sizeof(struct record));
  if (ra == NULL) {
    abort();
  }
  ra->id = 1;
  ra->score = 2;
  struct record *rb = (struct record *)malloc(sizeof(struct record));
  if (rb == NULL) {
    abort();
  }
  rb->id = 3;
  rb->score = 4;
  e->next = rest;
  e->a = ra;
  e->b = rb;
  e->key = key;
  return e;
}
