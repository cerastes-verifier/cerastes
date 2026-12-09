// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/own_payload_dispose.c
// Pins: 0073 items 8 and 12 (the payload rows at a predicate loop's ENTRY; Audit P note 9): the head entry's record is freed before the loop (`free(e->rec)` after the unfold the dereference inserts), so the loop begins without owning the whole allocation of the record: `permission` at the loop's invariant ("this loop begins without owning the whole allocation ... the loop's invariant needs the list `e` owns"; the text names the record `e->rec` (Audit P issue 4, fixed on p2; this test pins the tag and the line only)
// Pre-registered from record 0073 items 8 and 12 and Audit P note 9 (probe v/v10_loop_entry_freed.c: permission at the invariant), one error at the invariant clause, before any run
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

void entries_dispose_after_free(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  if (e != NULL) {
    free(e->rec);
  }
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))  // <- here
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(e);
    e = next;
  }
}
