// expect: error permission @ L25
// mode: c23, c++20
// twin: tests/memory/own_block_site_two_nodes_pair.c
// Pins: 0071 item 6: two sites, `h` and the node `h->items` points to (pair): the second exchange opens `q`, and the list behind `h` is no longer there
// Written in S14 session 2 for question 1421 (record 0071 item 6, last bullet), after the lowering: not pre-registered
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

void two_sites(struct folder *h, struct item *q)
    CERASTES_REQUIRES(h != NULL && cerastes_owns_block(h) && h->items == q && q != NULL)
    CERASTES_ENSURES(h != NULL && cerastes_owns_block(h) && q != NULL && cerastes_owns_block(q))
{
  CERASTES_FOLD(cerastes_owns_block(h));
}
