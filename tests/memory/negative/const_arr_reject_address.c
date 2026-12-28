// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L38
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: an element's address returned, stored through a pointer, compared with another pointer and tested against null
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

const struct P *back(void)
{
  return &T[1];  // <- here
}

void store(const struct P **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out))
{
  *out = &T[0];  // <- here
}

int same(const struct P *q)
{
  return q == &T[1];  // <- here
}

int main(void)
{
  return &T[1] != NULL;  // <- here
}
