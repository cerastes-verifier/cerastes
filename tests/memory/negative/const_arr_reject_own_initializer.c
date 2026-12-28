// expect: rejected cerastes-unsupported_declaration @ L21
// expect: rejected cerastes-unsupported_declaration @ L27
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a frozen array of structures and a matrix name themselves in their own initializers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

// Another unit defines it.
int peek(const int *p)
    CERASTES_ENSURES(true);

int structs(void)
{
  const struct P t[2] = {{1, peek(&t[0].x)}};  // <- here
  return t[0].x;
}

int rows(void)
{
  const int m[2][2] = {{1, peek(&m[0][0])}};  // <- here
  return m[0][0];
}
