// expect: error check @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed_owning.c
// Pins: record 0076 item 8 with a contract type: an `owning` `static` structure nobody hands out is still unknown after a call through the pointer in its exported owner
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int *data CERASTES_OWNING;
  int n;
};

typedef struct buf *buf_fn(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int take_buf(buf_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  static struct buf s;
  s.n = 1;
  struct buf *p = f();
  if (p != NULL) {
    CERASTES_CHECK(p != &s);
    free(p->data);
    p->data = NULL;
  }
  CERASTES_CHECK(s.n == 1);  // <- here
  return s.n > 0;
}
