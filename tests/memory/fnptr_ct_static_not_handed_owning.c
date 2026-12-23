// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (A) to (C) with contract types: an `owning` `static` structure that nobody hands out, beside the method for a type whose output is a structure of that type: accepted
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
  struct buf *p = f();
  if (p != NULL) {
    CERASTES_CHECK(p != &s);
    free(p->data);
    p->data = NULL;
  }
  return s.n > 0;
}
