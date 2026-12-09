// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 10 and 11 (a recursive disposer over a node with a link into another cycle): `shelves_dispose_rec` calls `entries_dispose(s->entries)` (item 11's argument form for a link whose pointee predicate is the ENTRY's, a call out of the cycle) and `shelves_dispose_rec(s->next)` (the recursion, its implied measure over the one instance of its `requires`); `free(s)` finds the block whole
// Pre-registered from record 0073 items 10 and 11 (the link's pointee predicate for the call argument's instance), before any run; verifies in both modes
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
    entries_dispose(s->entries);
    shelves_dispose_rec(s->next);
    free(s);
  }
}
