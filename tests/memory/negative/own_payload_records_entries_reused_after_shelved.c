// expect: error permission @ L103
// mode: c23, c++20
// twin: tests/memory/own_payload_records.c
// Pins: 0073 items 6, 8 and 12 (a hand-over used again, the consumer (E)): `main` puts the entry list `e` into the shelf and then disposes `e` as well: the instance went into the shelf (the shelf's predicate nests the entry list's), so the fold on demand at the call finds no block token: one `permission` at that call
// Pre-registered from record 0073 items 6, 8 and 12 and port.md (E), before any run; one error (UNSURE: that the call reports only `permission`: `entries_dispose` is a loop, not a recursion, so no `termination`)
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

struct shelf {
  CERASTES_OWNING struct shelf *next;
  CERASTES_OWNING struct entry *entries;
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

struct entry *entry_pop(struct entry *e)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct entry *next = e->next;
  struct record *rec = e->rec;
  free(rec);
  free(e);
  return next;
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

struct shelf *shelf_push(struct shelf *rest, struct entry *entries)
    CERASTES_REQUIRES((rest == NULL || cerastes_owns_block(rest)) && (entries == NULL || cerastes_owns_block(entries)))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct shelf *s = (struct shelf *)malloc(sizeof(struct shelf));
  if (s == NULL) {
    abort();
  }
  s->next = rest;
  s->entries = entries;
  return s;
}

void shelves_dispose(struct shelf *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))
{
  CERASTES_INVARIANT(s == NULL || cerastes_owns_block(s))
  while (s != NULL) {
    struct shelf *next = s->next;
    struct entry *entries = s->entries;
    entries_dispose(entries);
    free(s);
    s = next;
  }
}

int main(void)
{
  struct entry *e = NULL;
  e = entry_push(e, 1, 10);
  e = entry_push(e, 2, 20);
  e = entry_pop(e);
  struct shelf *s = NULL;
  s = shelf_push(s, e);
  entries_dispose(e);  // <- here
  shelves_dispose(s);
  return 0;
}
