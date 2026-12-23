// expect: error check @ L19
// mode: c23, c++20
// twin: tests/memory/static_local_ext_cover_not_escaped.c
// Pins: record 0076 item 8: beside an owner that is not escaped the value of `n` is known after the write through the result: the opposite claim is reported
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

static int use(int x)
{
  static int n = 0;
  int* p = get();
  n = x;
  if (p != NULL)
  {
    *p = 5;
    CERASTES_CHECK(n != x);  // <- here
  }
  return n < 0;
}

int main(void)
{
  return use(1);
}
