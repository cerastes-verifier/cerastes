// expect: rejected cerastes-predicate @ L23
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_new.c
// Pins: 0073 item 2 and question 565 (home M8): a user's predicate whose block atom is over a node of a MUTUAL cycle is refused as it is for a list or tree node (tag `predicate`): no user's predicate joins or nests a cycle of node predicates
// Pre-registered from record 0073 items 2 and own_tree_reject_predicates.c, before any run; one rejection
#include <cerastes.h>
#include <stdbool.h>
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

CERASTES_PREDICATE bool item_p(struct item *i)  // <- here
{
  return cerastes_owns_block(i);
}

void use_it(struct item *i)
    CERASTES_REQUIRES(item_p(i))
{
  (void)i;
}
