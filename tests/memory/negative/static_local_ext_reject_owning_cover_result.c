// expect: rejected cerastes-unsupported_declaration @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_not_handed_out.c
// Pins: record 0076 item 8 (A) (M8): handed out by type: the wrapper, which carries `s`'s atom, returns a `struct buf*` under `owns(*r)`, so an `owning` `static` structure is handed out and refused
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct buf* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

struct buf* wrap(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  return get();
}

int use(void)
{
  static struct buf s;  // <- here
  struct buf* p = get();
  if (p != NULL)
  {
    CERASTES_CHECK(p != &s);
    free(p->data);
    p->data = NULL;
  }
  return s.n > 0;
}
