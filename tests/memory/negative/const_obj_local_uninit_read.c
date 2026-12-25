// expect: error uninitialized @ L12
// c-only: C++ requires an initializer of a `const` object
// twin: tests/memory/const_obj_local_arrays.c
// Pins: a frozen array without an initializer holds no value: its flags are false
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

int use(void)
{
  const int a[2];
  return a[1];  // <- here
}
