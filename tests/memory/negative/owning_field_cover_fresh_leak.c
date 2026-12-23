// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/owning_field_cover.c
// Pins: record 0076 item 8, question 725 (the owner's (a)): a `static` structure with an `owning` member that `pick` hands out (`return &s;` under `owns(*r)`), carried by the declared-only `get`: refused at its declaration (M8); the leak this file pinned is in owning_field_cover_static_leak.c
// Pre-registered from record 0076 item 8 and question 725, written before the encoder existed: unsupported_declaration at the `static` local, L20
#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};

struct buf *get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

struct buf *pick(int c)
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  static struct buf s;
  struct buf *x = get();
  if (x == NULL) {
    return &s;
  }
  if (c != 0) {
    free(x->data);
    x->data = NULL;
    return &s;
  }
  return x;
}  // <- here

int user(void)
{
  struct buf *p = pick(0);
  return p->n;
}
