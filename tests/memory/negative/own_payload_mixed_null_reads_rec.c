// expect: error null-dereference @ L61
// mode: c23, c++20
// twin: tests/memory/own_payload_mixed_null.c
// Pins: 0073 item 2 (the payload clause is guarded): `entries_dispose` reads `rec->score` before it frees `rec`, which is NULL for an entry with no record: one `null-dereference` at the read (the instance does not promise a record)
// Pre-registered from record 0073 item 2, one error at the read (UNSURE: the category: `null-dereference` for a pointer that may be NULL; and that the read inside the unfolded node reports no `permission` too) . RESHAPED after the first run (a reshape, not a re-expectation: the cause and the categories are unchanged): the C++ front end warned `#550-D variable was set but never used` on the local the twin kept only for a `(void)` cast; the unused load and its cast are dropped (as own_nodes_shelf_entries_leak.c does), so every expected line is recomputed from the markers, before any run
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

struct entry *entry_push_bare(struct entry *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  e->next = rest;
  e->rec = NULL;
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
    if (rec->score < 0) {  // <- here
    }
    free(rec);
    free(e);
    e = next;
  }
}

int main(void)
{
  struct entry *e = entry_push_bare(NULL, 1);
  e = entry_push(e, 2, 20);
  e = entry_push_bare(e, 3);
  entries_dispose(e);
  return 0;
}
