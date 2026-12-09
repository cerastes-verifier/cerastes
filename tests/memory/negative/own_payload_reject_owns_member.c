// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 and the owner's amendment (Audit P issue 5; M8): `cerastes_owns(e->rec)` over a node's payload MEMBER in a contract: refused (the clause names the payload through its node: the node's predicate already carries the payload's block, a second route to it is no place the encoder models; before this amendment it was accepted and sound, six probes, but named nowhere)
// Pre-registered from record 0073 item 1 as amended and Audit P issue 5 (probes r/r08_owns_member.c, b/b1 to b6), one rejection at the `requires` clause (UNSURE: the tag `unsupported_annotation` and the line, which the edg-backend2's refusal decides), before any run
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

void touch_rec(struct entry *e)
    CERASTES_REQUIRES(e != NULL && cerastes_owns(e->rec))  // <- here
{
  e->key = 1;
}
