// expect: rejected cerastes-unsupported_annotation @ L14
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 1 and "Not built" (home M8: a marked owning member of a node; Audit P note 7): the payload member `p` is `ref_to_uninit`: refused at the member (no payload and no link: a marker on a node's member)
// Pre-registered from record 0073 "Not built" and Audit P note 7 (probe t/m1_marked_struct_payload.c), one rejection at the marked member (UNSURE: the line and the tag are the member's, as own_nodes_reject_marked_*.c), before any run . CORRECTED after the first run (question 160, classification (a), a prediction error in the line): a marked payload is reported once, at the owning LINK `next` (L14), not at the member `p`: "`struct node` is not a node because of member `p`, which is `ref_to_uninit`; M8, record 0073 item 1" (the agreed design, as for the refused pointees of own_payload_reject_array.c); the marker moved to the link
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;  // <- here
  CERASTES_OWNING CERASTES_REF_TO_UNINIT struct record *p;
  int key;
};

void use(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}
