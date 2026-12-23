// expect: error permission @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_address_arg_array_internal.c
// Pins: record 0076 Consequences, question 729: a `static` array as a range of an exported function cannot be passed under `owns` to a declared-only function
#include <cerastes.h>
#include <stddef.h>

void fill(int* p, int n)
    CERASTES_REQUIRES(n > 0 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));

int api(void)
{
  static int arr[4];
  fill(arr, 4);  // <- here
  return arr[0] < 0;
}

int main(void)
{
  return api();
}
