// expect: rejected cerastes-unsupported_declaration @ L21
// mode: c23, c++20
// twin: tests/memory/const_obj_local_dynamic.c
// Pins: a frozen structure names itself in its own initializer list
// Pre-registered from record 0078 item 2 (Part L), before any run
// Before Part C `(int *)&k` cannot be written; `const int *` lends it
#include <cerastes.h>
#include <stddef.h>

// Another unit defines it.
int peek(const int *p)
    CERASTES_ENSURES(true);

struct P {
  int x;
  int y;
};

int f(void)
{
  const struct P p = {1, peek(&p.x)};  // <- here
  return p.x;
}
