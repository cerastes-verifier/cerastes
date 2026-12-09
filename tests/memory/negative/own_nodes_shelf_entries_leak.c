// expect: error leak @ L64
// mode: c23, c++20
// twin: tests/memory/own_nodes_shelf.c
// Pins: 0073 item 12 (S59 (n) `s59_n_shelf_entries_leak_fail`): `shelves_dispose` frees each shelf without handing its entries to `entries_dispose`: the entry list's instance is held when the iteration ends and the loop does not carry it: one `leak` at the loop body's closing brace
// Pre-registered from record 0073 items 12 and S59 (n)'s twin, before any run; one error Reshaped after the first run (a test-writing error, approved by the orchestrator): the unused local `entries` (kept alive by `(void)entries;`) drew EDG's C++-mode warning #550 (set but never used), which fails a run that reaches Silicon; the local and its `(void)` line are removed, so the `leak` at the loop body's closing brace moved from L66 to L64, the same row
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
    free(s);
    s = next;
  }  // <- here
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
