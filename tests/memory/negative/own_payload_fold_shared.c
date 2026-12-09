// expect: error permission @ L48
// mode: c23, c++20
// twin: tests/memory/own_payload_fold_written_two.c
// Pins: 0073 item 8 (the sibling row between two payloads of one pointee type, at a WRITTEN fold; S59 (p), Audit P issue 1): `e->b = ra` makes the two payloads one block: the fold reports `permission` ("folds the list `e` owns while `e->a` and `e->b` point to the same object") at the `CERASTES_FOLD`
// Pre-registered from record 0073 item 8 and Audit P issue 1 (probe w/w05_written_fold_two_shared.c: permission at the fold, c23), one error at the fold, before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry2 {
  CERASTES_OWNING struct entry2 *next;
  CERASTES_OWNING struct record *a;
  CERASTES_OWNING struct record *b;
};

void sink(struct entry2 *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry2 *next = e->next;
    free(e->a);
    free(e->b);
    free(e);
    e = next;
  }
}

void fold_two(void)
{
  struct entry2 *e = (struct entry2 *)malloc(sizeof(struct entry2));
  if (e == NULL) {
    abort();
  }
  struct record *ra = (struct record *)malloc(sizeof(struct record));
  if (ra == NULL) {
    abort();
  }
  ra->id = 1;
  ra->score = 2;
  e->next = NULL;
  e->a = ra;
  e->b = ra;
  CERASTES_FOLD(cerastes_owns_block(e));  // <- here
  sink(e);
}
