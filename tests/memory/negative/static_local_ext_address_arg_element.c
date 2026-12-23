// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_array_internal.c
// Pins: record 0076 Consequences, question 729: an element of a `static` array of an exported function cannot be passed under `owns` to a declared-only function
#include <cerastes.h>
#include <stddef.h>

void init_int(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int api(void)
{
  static int arr[4];
  init_int(&arr[2]);  // <- here
  return arr[0] < 0;
}

int main(void)
{
  return api();
}
