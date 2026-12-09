// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 4 and "Not built" (home M4.8, as record 0071): a block site over a node that has a payload beside its link: `cerastes_owns_block(e)` of the node itself would cover the link leaf with the instance and leave the payload's block with no place: refused at the atom; a node with a payload is handed over folded (`cerastes_owns_block` over the pointer in the instance form `e == NULL || cerastes_owns_block(e)`, as every other test of this area)
// Pre-registered from record 0073 item 4 and own_list_reject_sibling_under_site.c (the same refusal for a holder), one rejection at the `requires` (UNSURE: the tag `unsupported_annotation` and the line: the clause), before any run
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

void touch(struct entry *e)
    CERASTES_REQUIRES(cerastes_owns_block(e))  // <- here
{
  (void)e;
}
