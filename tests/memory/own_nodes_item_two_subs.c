// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 6 and 8 (two links of ONE other predicate, the sibling row): `item2` has two links to `folder` (`sub` and `alt`); `item2_new` stores two DIFFERENT folders (two instances in one `requires`: the entry's two units cannot share a pointer, so the sibling row `i->sub == NULL || i->sub != i->alt` holds at the return's fold on demand)
// Pre-registered from record 0073 items 6 and 8 (the sibling row stands only between two links of ONE pointee predicate, item 8), before any run; verifies in both modes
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

struct item2 *item2_new(struct folder *g, struct folder *h)
    CERASTES_REQUIRES((g == NULL || cerastes_owns_block(g)) && (h == NULL || cerastes_owns_block(h)))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct item2 *i = (struct item2 *)malloc(sizeof(struct item2));
  if (i == NULL) {
    abort();
  }
  i->next = NULL;
  i->sub = g;
  i->alt = h;
  i->size = 0;
  return i;
}
