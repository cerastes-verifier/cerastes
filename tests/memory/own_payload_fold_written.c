// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 8 and 16 (the WRITTEN fold's payload rows, `fold_stmt` -> `payload_rows`; Audit P issue 1): `CERASTES_FOLD(cerastes_owns_block(e))` over a node built by hand (a record written whole, stored in `e->rec`): the fold runs the link's rows, then the payload's block rows (the whole allocation, offset 0, liveness, every cell has a value); the folded list is then handed to `entries_dispose`
// Pre-registered from record 0073 items 8 and 16 and Audit P issue 1 (probe w/w03_written_fold_ok.c: verifies), before any run, before any run; verifies in both modes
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
  CERASTES_FOLD(cerastes_owns_block(e));
  entries_dispose(e);
}
