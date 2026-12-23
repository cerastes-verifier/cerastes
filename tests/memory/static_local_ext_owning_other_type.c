// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: handed out is a test of types: the wrapper carries `s`'s atom but returns another structure, which `s` cannot cover, so the `owning` `static` structure is not handed out and is accepted
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct buf
{
  int* data CERASTES_OWNING;
  int n;
};

struct other
{
  long v;
};

struct other* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

struct other* wrap(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r))
{
  return get();
}

int use(void)
{
  static struct buf s;
  if (s.data == NULL)
  {
    s.data = (int*)malloc(sizeof(int));
    if (s.data != NULL)
    {
      *s.data = 1;
    }
  }
  struct other* o = get();
  if (o != NULL)
  {
    o->v = 1;
  }
  return s.n > 0;
}
