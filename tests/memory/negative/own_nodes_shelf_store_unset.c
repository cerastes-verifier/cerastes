// expect: error uninitialized @ L55
// expect: error permission @ L55
// expect: error leak @ L56
// mode: c23, c++20
// twin: tests/memory/own_nodes_shelf.c
// Pins: 0073 items 7 and 8 (the fold on demand over a link into another predicate): `shelf_push` never writes `s->entries`: the link's flag row (`uninitialized`) and the nested held row for the ENTRY instance (`permission`) fail at the `return`: one cause, two errors at one line; the argument `entries` stays held (so a leak may follow: UNSURE)
// Pre-registered from record 0073 items 7 and 8 by the pattern of own_list_create_next_unset.c, before any run; two errors at the return (UNSURE: a `leak` of `entries` at the closing brace beside them: the first run decides, the header then says so) First-run correction (question 160, approved by the orchestrator): the run also reported `leak` at the closing brace ("`shelf_push` may return while it still owns a list of `entry`, which its `ensures` does not hand back"): the forgotten store `s->entries = entries` leaves the parameter's list held, one cause on a second line, as the header's UNSURE said; the expect lines moved by one for the added line (the two registered errors at the `return` are now L55, the new `leak` at the closing brace L56)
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
  (void)entries;
  return s;  // <- here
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
