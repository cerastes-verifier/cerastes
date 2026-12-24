#include <cerastes.h>
#include <stdlib.h>
struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int size; };
struct folder { CERASTES_OWNING struct item *items; int id; };
struct cab { CERASTES_OWNING struct folder *root; };
void second(struct cab *c)
    CERASTES_REQUIRES(cerastes_owns_block(c) && c->root != NULL)
    CERASTES_ENSURES(cerastes_owns_block(c))
{
  struct folder *f = c->root;
  struct item *i = f->items;
  if (i == NULL) { abort(); }
  i->size = 1;
}
