// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 8 and 12 (two payloads at a loop): the dispose loop opens `e` (inserted `unfold`), frees both records and the node; the back edge's token row finds nothing left
// Pre-registered from record 0073 items 2, 8, 12, before any run, before any run; verifies in both modes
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
  int key;
};

struct entry2 *entry2_push(struct entry2 *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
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
  e->next = rest;
  e->a = ra;
  e->b = rb;
  e->key = key;
  return e;
}

void entries2_dispose(struct entry2 *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry2 *next = e->next;
    struct record *a = e->a;
    struct record *b = e->b;
    free(a);
    free(b);
    free(e);
    e = next;
  }
}
