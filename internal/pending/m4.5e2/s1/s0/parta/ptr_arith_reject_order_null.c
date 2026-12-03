// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23
// twin: tests/memory/ptr_arith_order.c
// Pins: 0065 item 5: an ordering against a null constant is rejected (clang and GCC warn in C by default, -Wcompare-distinct-pointer-types, and both refuse it in C++, so this pin is C only: EDG's C++ front end may refuse first); the tag is the test-mutator's reading, to confirm
// Pre-registered from record 0065 item 5 and the compiler cells (build/m4.5e2/s0/cells-table.txt c02), before any run
#include <cerastes.h>
#include <stddef.h>

int ordered_null(int *p)
{
  return p < NULL;  // <- here
}
