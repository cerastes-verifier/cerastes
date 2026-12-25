// expect: rejected cerastes-unsupported_declaration @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_local_dynamic.c
// Pins: a frozen array names itself in its own initializer list
// Pre-registered from record 0078 item 2 (Part L), before any run
// Before Part C `(int *)&k` cannot be written; `const int *` lends it
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it.
int peek(const int *p)
    CERASTES_ENSURES(true);

int f(void)
{
  const int a[2] = {1, peek(&a[0])};  // <- here
  return a[0];
}
