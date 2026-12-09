// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/own_nodes_item_two_subs.c
// Pins: 0073 item 8 (the sibling row between two links of one other predicate): `item2_new` stores the one folder `g` into both `sub` and `alt`: the sibling row `i->sub == NULL || i->sub != i->alt` fails at the return's fold on demand: one `permission` at the `return` ("... while `i->sub` and `i->alt` point to the same node"); without the row Viper's own fold would fail
// Pre-registered from record 0073 items 8 and S59 (t)'s sibling-row twin for a link into another predicate, before any run; one error
#include <cerastes.h>
#include <stdlib.h>

struct folder;

struct item2 {
  CERASTES_OWNING struct item2 *next;
  CERASTES_OWNING struct folder *sub;
  CERASTES_OWNING struct folder *alt;
  int size;
};

struct folder {
  CERASTES_OWNING struct item2 *items;
  int id;
};

struct item2 *item2_new(struct folder *g)
    CERASTES_REQUIRES(g == NULL || cerastes_owns_block(g))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct item2 *i = (struct item2 *)malloc(sizeof(struct item2));
  if (i == NULL) {
    abort();
  }
  i->next = NULL;
  i->sub = g;
  i->alt = g;
  i->size = 0;
  return i;  // <- here
}
