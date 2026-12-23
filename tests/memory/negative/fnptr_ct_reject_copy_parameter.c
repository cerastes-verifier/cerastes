// expect: rejected cerastes-unsupported_attribute @ L11
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_values.c
// Pins: record 0076 item 1 (M8): an attribute on a parameter that copies the function type, with its contract, past the typedef is refused, never read as a plain type
#include <cerastes.h>
#include <stddef.h>

typedef int limit_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

int use(limit_fn *f __attribute__((noreturn)))  // <- here
{
  return f != NULL;
}
