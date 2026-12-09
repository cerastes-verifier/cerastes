// expect: error leak @ L63
// mode: c23, c++20
// twin: tests/memory/own_nodes_shelf_rec.c
// Pins: 0073 items 11 and 12 (a call out of the cycle that is forgotten): `shelves_dispose_rec` without `entries_dispose(s->entries)`: the entry list's instance is held at the end of the function: one `leak` at the closing brace
// Pre-registered from record 0073 items 11 and 12, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct entry {
  CERASTES_OWNING struct entry *next;
  int key;
};

struct shelf {
  CERASTES_OWNING struct shelf *next;
  CERASTES_OWNING struct entry *entries;
};

struct entry *entry_push(struct entry *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  e->next = rest;
  e->key = key;
  return e;
}

void entries_dispose(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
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

void shelves_dispose_rec(struct shelf *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))
{
  if (s != NULL) {
    shelves_dispose_rec(s->next);
    free(s);
  }
}  // <- here
