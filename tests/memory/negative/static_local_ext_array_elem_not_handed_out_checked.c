// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/static_local_ext_array_elem_not_handed_out.c
// Pins: record 0076 item 8: the declared-only function carries `s`'s atom, so the element set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

struct wrap
{
  int arr[4];
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(int x)
{
  static struct wrap s;
  s.arr[1] = x;
  int* a = get();
  *a = 1;
  CERASTES_CHECK(s.arr[1] == x);  // <- here
  return s.arr[1] < 0;
}
