// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 1, 2 and 8 (two payloads of different pointee types: a structure and an `int`; no sibling row between them: the row is per pair of payloads of ONE pointee type): `weighted_push` stores both, the dispose loop frees all three blocks
// Pre-registered from record 0073 items 1, 2 and 8, before any run, before any run; verifies in both modes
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
  *wt = w;
  e->next = rest;
  e->rec = rec;
  e->weight = wt;
  return e;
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
