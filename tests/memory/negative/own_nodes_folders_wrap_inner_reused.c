// expect: error permission @ L97
// mode: c23, c++20
// twin: tests/memory/own_nodes_folders.c
// Pins: 0073 items 8 and 10 (a hand-over used again, the consumer (F)): `folder_wrap(a, 2)` takes the folder `a` into its new item; `main` disposes `b`, which owns `a` through its item, and then disposes `a` as well: the instance over `a` went with `b`, so the fold on demand at the call finds no block token: one `permission` at that call (a second owner of one folder)
// Pre-registered from record 0073 items 8 and 10 and port.md (F), before any run; one error. First-run correction (question 160): the first shape, `folder_dispose(a);` right after `folder_wrap(a, 2)` and before `folder_add(b, 10);`, gave the expected `permission` at the reuse and a second, consequential `permission` at the next call (`folder_add(b, 10)`: the failed call left `b`'s block not owned); same cause, so the reuse was moved to the end, after `folder_dispose(b);`, and the expect line moved from L95 to L97. No `termination` was reported at the call in either shape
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

void folder_add(struct folder *f, int size)
    CERASTES_REQUIRES(cerastes_owns_block(f))
    CERASTES_ENSURES(cerastes_owns_block(f))
{
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = f->items;
  i->sub = NULL;
  i->size = size;
  f->items = i;
}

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
  CERASTES_FOLD(cerastes_owns_block(i));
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
  struct folder *a = folder_new(1);
  struct folder *b = folder_wrap(a, 2);
  folder_add(b, 10);
  folder_dispose(b);
  folder_dispose(a);  // <- here
  return 0;
}
