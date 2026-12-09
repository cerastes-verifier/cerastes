// expect: error permission @ L62
// mode: c23, c++20
// Two entries share one record: the second `entries_dispose` finds the record already owned by the first.
// Derived from tests/memory/negative/own_payload_shared_record.c.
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
  rec->score = 0;
  e->next = rest;
  e->rec = rec;
  e->key = key;
  return e;
}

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

int main(void)
{
  struct entry *a = entry_push(NULL, 1, 10);
  struct entry *b = entry_push(NULL, 2, 20);
  struct record *r = a->rec;
  struct record *old = b->rec;
  free(old);
  b->rec = r;
  entries_dispose(a);
  entries_dispose(b);
  return 0;
}
// end::source[]
