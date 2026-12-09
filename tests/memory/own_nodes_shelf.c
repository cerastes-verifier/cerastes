// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 4, 6, 7, 8 and 12 over port.md (E)'s `shelf` (a link into ANOTHER cycle), without the payload: `entry` is a list node (its one link points to its own type); `shelf` is a node whose second link `entries` points to the entry list, so its predicate nests the ENTRY predicate (item 2: a link's pointee predicate, not its own); `shelf_push` has two instances of two predicates in one `requires` (the pair row of item 6 for empty instances: `shelf_push(NULL, NULL)` is the empty shelf of an empty list); `shelves_dispose` is a predicate loop that hands each shelf's entries, a variable its body declares, to their disposer (item 14); `main` puts two entry lists on two shelves and disposes the shelves
// Pre-registered from record 0073 items 2, 4, 6, 7, 8, 12 and 14 and port.md (E)'s shelf, S59 (n) (verifies), before any run; verifies in both modes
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
  struct entry *e = entry_push(NULL, 1);
  e = entry_push(e, 2);
  struct entry *d = entry_push(NULL, 3);
  struct shelf *s = shelf_push(NULL, e);
  s = shelf_push(s, d);
  shelves_dispose(s);
  return 0;
}
