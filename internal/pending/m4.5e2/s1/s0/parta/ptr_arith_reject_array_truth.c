// expect: rejected cerastes-array_address_null_test @ L11
// mode: c23, c++20
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 2 (trap 7) and 0059 item 4: a + 1 in a truth test of a named array is never null and GCC says so (-Waddress at -Wall, both modes; clang is silent): rejected like the array address tests; the tag is the test-mutator's reading, to confirm
// Pre-registered from record 0065 item 2 and the compiler cells (build/m4.5e2/s0/cells-table.txt c01), before any run
#include <cerastes.h>

int truth(void)
{
  int a[3] = {1, 2, 3};
  if (a + 1) {  // <- here
    return a[0];
  }
  return 0;
}
