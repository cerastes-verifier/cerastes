// expect: error permission @ L26
// expect: error lifetime @ L26
// mode: c23, c++20
// twin: tests/memory/own_nodes_item_site.c
// Pins: 0073 item 7 (the store row for a link whose pointee is ANOTHER predicate): `item_set_sub` stores the parameter `g`, a folder the function neither holds as a block nor by an instance, into `i->sub` (the old `sub` is NULL): the row `g != null ==> (the token of g's block || perm(PL_folder(g)) >= write)` fails: `permission` at the store, and `lifetime` for the unheld pointer used, two errors at one line, one cause (the pattern of own_list_store_unheld.c)
// Pre-registered from record 0073 items 7 and own_list_store_unheld.c (two errors at one line, one cause), before any run; UNSURE: whether the two come out as there Reshaped after the first run (a test-writing error, no expect line changed, approved by the orchestrator): the first version left `i->next` unconstrained, so `free(i)` also dropped a held item list and the run reported a second, real `leak` at the closing brace; the `requires` now says `i->next == NULL`, so the store of the unheld `g` is the one cause
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

void item_set_sub(struct item *i, struct folder *g)
    CERASTES_REQUIRES(cerastes_owns_block(i) && i->sub == NULL && i->next == NULL)
{
  i->sub = g;  // <- here
  free(i);
}
