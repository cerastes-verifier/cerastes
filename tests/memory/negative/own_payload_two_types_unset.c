// expect: error uninitialized @ L42
// mode: c23, c++20
// twin: tests/memory/own_payload_two_types.c
// Pins: 0073 item 8 (every payload's rows run, not the first's only): the `int` payload `weight` is never written: the fold on demand at the `return` reports its cell's flag row: one `uninitialized` at the `return` (the structure payload's rows, before it, hold)
// Pre-registered from record 0073 item 8, one error at the `return`, before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct weighted {
  CERASTES_OWNING struct weighted *next;
  CERASTES_OWNING struct record *rec;
  CERASTES_OWNING int *weight;
};

struct weighted *weighted_push(struct weighted *rest, int w)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct weighted *e = (struct weighted *)malloc(sizeof(struct weighted));
  if (e == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = 1;
  rec->score = 2;
  int *wt = (int *)malloc(sizeof(int));
  if (wt == NULL) {
    abort();
  }
  (void)w;
  e->next = rest;
  e->rec = rec;
  e->weight = wt;
  return e;  // <- here
}

void weighted_dispose(struct weighted *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct weighted *next = e->next;
    struct record *rec = e->rec;
    int *weight = e->weight;
    free(rec);
    free(weight);
    free(e);
    e = next;
  }
}
