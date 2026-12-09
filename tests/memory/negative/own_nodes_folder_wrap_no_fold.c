// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_nodes_folder_wrap.c
// Pins: 0073 item 8 (the held row of a link into another predicate; S59 (m) `s59_m_wrap_nofold_fail`): `folder_wrap` without its written fold: the return's fold on demand closes `f` one node deep and its nested held row for `f->items` (the ITEM instance over `i`) fails: one `permission` at the return
// Pre-registered from record 0073 items 8 and S59 (m)'s twin (the held row at the return), before any run; one error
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

struct folder *folder_wrap(struct folder *inner, int id)
    CERASTES_REQUIRES(inner == NULL || cerastes_owns_block(inner))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = NULL;
  i->sub = inner;
  i->size = 0;
  f->items = i;
  f->id = id;
  return f;  // <- here
}
