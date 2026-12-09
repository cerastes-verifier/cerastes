// expect: error permission @ L48
// mode: c23, c++20
// twin: tests/memory/own_payload_loop_invariant_live.c
// Pins: record 0073 (the owner's answer of 2026-12-09, session 4, Q-s4-1; Audit D should-fix 1): the record is freed BEFORE the loop whose invariant claims `cerastes_live(c->rec)`: `permission` at the invariant ("enters this loop without `c->rec` pointing to a live object, which its invariant needs"): one error
// Pre-registered from Audit D's probe V8 (scratch p3/V8_live_inv_freed.c: `permission` at the loop), before any run in this file; one error at the invariant clause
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

void g1(struct entry *e)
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
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_live(c->rec))  // <- here
  while (i < 3) {
    i++;
  }
  struct entry *nx = c->next;
  free(c);
  drop(nx);
}
