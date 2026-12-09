// expect: error uninitialized @ L32
// mode: c23, c++20
// twin: tests/memory/own_payload_store.c
// Pins: 0073 items 7 and 8 (the fold over the new record's cells): the new record's `score` is never written: the fold on demand at the end reports that cell's flag row: one `uninitialized` at the closing brace
// Pre-registered from record 0073 items 7 and 8, one error at the closing brace, before any run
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

void entry_replace_rec(struct entry *e, int id)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(e == NULL || cerastes_owns_block(e))
{
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  struct record *old = e->rec;
  free(old);
  e->rec = rec;
}  // <- here
