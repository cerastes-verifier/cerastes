// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed.c
// Pins: record 0076 item 8 (A) (M8) with a contract type: an `owning` `static` structure that a function hands out, carried by the method for a type: refused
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

struct buf *where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static struct buf s;  // <- here
  return &s;
}

int take_buf(buf_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  struct buf *p = f();
  return p == NULL;
}
