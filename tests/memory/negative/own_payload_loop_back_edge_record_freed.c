// expect: error permission @ L33
// mode: c23, c++20
// twin: tests/memory/own_payload_dispose.c
// Pins: 0073 items 8 and 12 (the payload rows at a predicate loop's BACK EDGE; Audit P note 9): after `e = next` the loop frees the NEXT entry's record (`free(e->rec)`), so the iteration ends without owning the whole allocation of that record: `permission` at the body's closing brace ("an iteration of this loop ends without owning the whole allocation ..."; the text names the record `e->rec` (Audit P issue 4, fixed on p2; this test pins the tag and the line only)
// Pre-registered from record 0073 items 8 and 12 and Audit P note 9 (probe v/v11_back_edge_freed.c: permission at the back edge), one error at the body's closing brace, before any run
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

void entries_dispose_back_edge(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(e);
    e = next;
    if (e != NULL) {
      free(e->rec);
    }
  }  // <- here
}
