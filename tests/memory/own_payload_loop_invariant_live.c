// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0073 (the owner's answer of 2026-12-09, session 4, Q-s4-1: `cerastes_owns_block` and `cerastes_live` of a node's payload member in a loop invariant stay accepted; Audit D should-fix 1): `cerastes_live(c->rec)`, the payload's liveness named through an open node's payload member, in a LOOP INVARIANT (own_payload_loop_invariant_block_site.c's program with `cerastes_live` in place of `cerastes_owns_block`): `g1` opens the head node `c` (inserted unfold), the invariant claims that the record is live, the loop runs, then the record and the node are freed
// Pre-registered from Audit D's probe V7 (build/m4.5f5/s4 scratch p3/V7_live_inv.c: verifies), before any run in this file; verifies in both modes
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
  int i = 0;
  CERASTES_DECREASES(3 - i)
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_live(c->rec))
  while (i < 3) {
    i++;
  }
  struct entry *nx = c->next;
  free(rc);
  free(c);
  drop(nx);
}
