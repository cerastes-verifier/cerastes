#include <cerastes.h>
#include <stdlib.h>
struct folder;
struct item { CERASTES_OWNING struct item *next; CERASTES_OWNING struct folder *sub; int size; };
struct folder { CERASTES_OWNING struct item *items; int id; };
void tf(struct folder *f) CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f)) CERASTES_ENSURES(f == NULL || cerastes_owns_block(f)) { (void)f; }
void ok(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  struct folder *g = i->sub; if (g == NULL) abort();
  struct item *j = g->items; if (j == NULL) abort();
  j->size = 1;
  tf(f);
  abort();
}
void cyc(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  if (i->sub != NULL) abort();
  i->sub = f;
  tf(f);
  abort();
}
void shared(struct folder *f) CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && f != NULL)
{ struct item *i = f->items; if (i == NULL) abort();
  struct item *j = i->next; if (j == NULL) abort();
  if (j->sub != NULL) abort();
  j->sub = i->sub;
  if (i->sub == NULL) abort();
  tf(f);
  abort();
}
