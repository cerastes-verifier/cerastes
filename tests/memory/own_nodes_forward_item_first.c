// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 1 (the node test reads the front end's field lists, in either declaration order): the mirror of own_nodes_folder_new.c's order: `struct folder;` is declared first and `item` is defined before `folder`; the same cycle, the same predicates, `folder_new`, the two disposers and a `main` that makes and disposes a folder
// Pre-registered from record 0073 items 1, before any run (P90 (a): both orders carry `cerastes::owning` on the field, the type as written), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct folder;

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct folder *folder_new(int id)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  f->items = NULL;
  f->id = id;
  return f;
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f));

void items_dispose(struct item *i)
    CERASTES_REQUIRES(i == NULL || cerastes_owns_block(i))
{
  if (i != NULL) {
    folder_dispose(i->sub);
    items_dispose(i->next);
    free(i);
  }
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_dispose(f->items);
    free(f);
  }
}

int main(void)
{
  struct folder *f = folder_new(1);
  folder_dispose(f);
  return 0;
}
