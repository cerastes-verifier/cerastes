// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 as amended (Audit P issue 5; M8; Re-read P issue 2): `cerastes_owns(e->rec->id)`, a place REACHED THROUGH a node's payload, in a `requires`: refused at the `requires` line ("`cerastes_owns` of the payload `rec` of a node, or of a place reached through it")
// Pre-registered from record 0073 item 1 as amended and Re-read P issue 2 (the auditor's probe q2/a03_owns_rec_id.c: `cerastes-unsupported_annotation` at the `requires`), one rejection at the `requires`, before any run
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

void touch_id(struct entry *e)
    CERASTES_REQUIRES(e != NULL && cerastes_owns(e->rec->id))  // <- here
{
  (void)e;
}
