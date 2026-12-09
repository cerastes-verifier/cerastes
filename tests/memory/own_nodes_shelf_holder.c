// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2, 4 and 11 (a holder of a list of shelves, a link whose pointee is a node of another cycle, and the owner's through-a-holder forms): `struct world` is not a node (nothing points back); its block site covers `w->shelves` with the SHELF instance; `world_add` stores `w->shelves = shelf_push(w->shelves, NULL)` (the store through a holder: the call assigned to a local the reader makes, then the store), `world_clear` calls `shelves_dispose(w->shelves)` (the argument through a holder, no `unfold` first) and stores NULL, `world_release` disposes and frees the holder. Reshaped after the regeneration (a test-writing error, no expect line involved): `world_add` took the entry list as a parameter beside the site `cerastes_owns_block(w)` in one `requires`, which record 0069 item 4 refuses (an instance beside a block site in one contract); it now takes no list and stores `shelf_push(<old list>, NULL)`, an empty shelf, so the holder form (the store through a holder of a call that takes the leaf's tree) is what the test pins
// Pre-registered from record 0073 items 2, 4 and 11 (`Through a holder`, the owner: argument and store both built), before any run; verifies in both modes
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

struct world {
  CERASTES_OWNING struct shelf *shelves;
};

struct world *world_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->shelves == NULL)
{
  struct world *w = (struct world *)malloc(sizeof(struct world));
  if (w == NULL) {
    abort();
  }
  w->shelves = NULL;
  return w;
}

void world_add(struct world *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
    CERASTES_ENSURES(cerastes_owns_block(w))
{
  w->shelves = shelf_push(w->shelves, NULL);
}

void world_clear(struct world *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
    CERASTES_ENSURES(cerastes_owns_block(w))
{
  shelves_dispose(w->shelves);
  w->shelves = NULL;
}

void world_release(struct world *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
{
  shelves_dispose(w->shelves);
  free(w);
}

int main(void)
{
  struct world *w = world_new();
  world_add(w);
  world_clear(w);
  world_release(w);
  return 0;
}
