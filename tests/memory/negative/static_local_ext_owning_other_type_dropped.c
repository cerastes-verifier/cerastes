// expect: error leak @ L47
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_other_type.c
// Pins: record 0076 item 8: the accepted local holds a block or null after the call: overwriting the member without `free` drops it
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
  if (s.data != NULL)
  {
    s.data = NULL;  // <- here
  }
  return s.n > 0;
}
