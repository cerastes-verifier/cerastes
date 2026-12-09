// expect: rejected cerastes-unsupported_annotation @ L29
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 as amended (Audit P issue 5; M8; Re-read P issue 2): `cerastes_owns(c->rec)` over a node's payload member in a LOOP INVARIANT: refused at the invariant line (the refusal's loop-invariant branch had no test; own_payload_reject_owns_member.c is the `requires` position)
// Pre-registered from record 0073 item 1 as amended and Re-read P issue 2 (the auditor's probe q3/l01_inv_rec.c: `cerastes-unsupported_annotation` at the invariant line), one rejection at the invariant clause, before any run . RESHAPED after the first run (a test-writing error, classification (b): the loop had no `CERASTES_DECREASES`, which adds an unrelated `missing_decreases` rejection at the loop; the clause is added after the invariant, the expect line is unchanged)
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

void walk(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  if (e == NULL) {
    return;
  }
  struct entry *c = e;
  struct record *rc = c->rec;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns(c->rec))  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  free(rc);
  struct entry *nx = c->next;
  free(c);
  walk(nx);
}
