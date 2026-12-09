// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0073 (ACCEPTED, session 3; the owner answered on 2026-12-09, session 4: keep it accepted, not refused M8 like `owns`/`reads`; Re-read P issue 3): `cerastes_owns_block(c->rec)`, the payload's block named through an open node's payload member, in a LOOP INVARIANT: an older rule accepts it (sound in the re-read's probes, the lint passes it): `g1` opens the head node `c` (inserted unfold), the invariant claims the record's block, the loop runs, then the record and the node are freed
// Pre-registered from Re-read P (the auditor's probe rr-p/s/s3_inv_block_site_over_payload.c, g1: verifies), before any run; verifies in both modes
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
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns_block(c->rec))
  while (i < 3) {
    i++;
  }
  struct entry *nx = c->next;
  free(rc);
  free(c);
  drop(nx);
}
