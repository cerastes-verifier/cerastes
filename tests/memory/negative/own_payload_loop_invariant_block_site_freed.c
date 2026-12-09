// expect: error permission @ L48
// mode: c23, c++20
// twin: tests/memory/own_payload_loop_invariant_block_site.c
// Pins: record 0073 (ACCEPTED, session 3; see the positive): the record is freed BEFORE the loop whose invariant claims its block: `permission` at the invariant ("the invariant of this loop needs to own the whole allocation `c->rec` points to, without owning it"): one error
// Pre-registered from Re-read P (probe rr-p/s/s3_inv_block_site_over_payload.c, g2: `permission` at the invariant on p2), before any run; one error at the invariant clause
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  int key;
};

void drop(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(e);
    e = next;
  }
}

void g2(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  if (e == NULL) {
    return;
  }
  struct entry *c = e;
  struct record *rc = c->rec;
  if (rc == NULL) {
    drop(c);
    return;
  }
  free(rc);
  int i = 0;
  CERASTES_DECREASES(3 - i)
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns_block(c->rec))  // <- here
  while (i < 3) {
    i++;
  }
  struct entry *nx = c->next;
  free(c);
  drop(nx);
}
