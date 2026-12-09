// expect: error leak @ L28
// mode: c23, c++20
// The loop frees each entry but not its record: the record is still owned when the iteration ends.
// Derived from tests/memory/negative/own_payload_dispose_record_leaks.c.
// tag::source[]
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
    free(e);
    e = next;
  }
}
// end::source[]
