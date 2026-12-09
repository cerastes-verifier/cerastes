// expect: error invalid-free @ L28
// mode: c23, c++20
// twin: tests/memory/own_payload_dispose.c
// Pins: 0073 items 6 and 12 at a loop: `free(rec)` twice in the body: one `invalid-free` at the second `free`
// Pre-registered from record 0073 items 6 and 12, one error at the second `free(rec)`, before any run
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

void entries_dispose(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(rec);  // <- here
    free(e);
    e = next;
  }
}
