// expect: error uninitialized @ L36
// mode: c23, c++20
// An entry is handed over with a record whose `score` was never written: every cell of the record needs a value at the hand-over.
// Derived from tests/memory/negative/own_payload_push_score_unset.c.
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

struct entry *entry_push(struct entry *rest, int key, int id)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  e->next = rest;
  e->rec = rec;
  e->key = key;
  return e;
}
// end::source[]
