// expect: rejected cerastes-unsupported_annotation @ L21
// mode: c23, c++20
// twin: tests/memory/own_payload_push.c
// Pins: 0073 item 4 and "Not built" (home M4.8; Audit P note 6): a block site over the RESULT in the `ensures` (`r != NULL && cerastes_owns_block(r)`) of a node with a payload beside its link: the site would cover the link leaf with the instance and leave the payload's block with no place: refused at the atom (the pin own_payload_reject_site_over_node.c is the `requires` position)
// Pre-registered from record 0073 item 4 and Audit P note 6 (probe r/r01_ensures_site.c), one rejection at the `ensures` (UNSURE: the line and the tag are the `ensures` clause's: the encoder's new branch), before any run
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

struct entry *make_site(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))  // <- here
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  e->next = NULL;
  e->rec = NULL;
  e->key = 0;
  return e;
}
