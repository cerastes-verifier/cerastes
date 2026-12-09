// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/own_payload_fold_written.c
// Pins: 0073 item 8 at a written fold (the payload's token must be held): `free(rec)` before the fold: the fold reports `permission` ("folds the list `e` owns, which needs to own the whole allocation `e->rec` points to, without owning it") at the `CERASTES_FOLD`
// Pre-registered from record 0073 item 8 and Audit P issue 1 (probe w/w02_written_fold_freed.c: permission at the fold, c23), one error at the fold, before any run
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
    free(e);
    e = next;
  }
}

void fold_and_dispose(void)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = 1;
  rec->score = 2;
  e->next = NULL;
  e->rec = rec;
  e->key = 0;
  free(rec);
  CERASTES_FOLD(cerastes_owns_block(e));  // <- here
  entries_dispose(e);
}
