// expect: rejected cerastes-unsupported_annotation @ L26
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_dispose.c
// Pins: 0073 item 10 and "Not built" (home M8), across two predicates: a recursion cycle that mixes an instance measure (`folder_ping`, implied) with an integer one (`items_pong`, written over `k`): refused naming M8, as own_tree_reject_cycle_mixed_measures.c's for one predicate
// Pre-registered from record 0073 items 10 and "Not built", before any run; one rejection (UNSURE: the tag and the line, as that test's: the first run fixes both, the message must name M8)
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

void items_pong(struct item *i, int k)
    CERASTES_REQUIRES((i == NULL || cerastes_owns_block(i)) && 0 <= k && k <= 100)
    CERASTES_DECREASES(k);

void folder_ping(struct folder *f)  // <- here
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_pong(f->items, 3);
    free(f);
  }
}

void items_pong(struct item *i, int k)
    CERASTES_REQUIRES((i == NULL || cerastes_owns_block(i)) && 0 <= k && k <= 100)
    CERASTES_DECREASES(k)
{
  if (k > 0) {
    folder_ping(NULL);
  }
  if (i != NULL) {
    free(i);
  }
}
