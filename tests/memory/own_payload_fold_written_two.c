// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 8 (the sibling row at a written fold; Audit P issue 1): a node with two payloads of one pointee type, built by hand with two DIFFERENT records and folded by `CERASTES_FOLD`: the sibling row `e->a == null || e->a != e->b` holds
// Pre-registered from record 0073 item 8 and Audit P issue 1 (probe w/w05_written_fold_two_shared.c with `b` a second record), before any run, before any run; verifies in both modes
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
  struct record *rb = (struct record *)malloc(sizeof(struct record));
  if (rb == NULL) {
    abort();
  }
  rb->id = 3;
  rb->score = 4;
  e->next = NULL;
  e->a = ra;
  e->b = rb;
  CERASTES_FOLD(cerastes_owns_block(e));
  sink(e);
}
