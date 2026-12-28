// expect: error check @ L21
// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/const_arr_member_ptr.c
// Pins: a wrong element of a pointer array member: a listed one and a zero-filled one
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct hub {
  int *p[3];
  int n;
};

static int x = 3;
static int y = 4;
static const struct hub H = {{&x, &y}, 2};

static int listed(void)
{
  CERASTES_CHECK(H.p[1] == &x);  // <- here
  return 0;
}

int main(void)
{
  CERASTES_CHECK(H.p[2] == &y);  // <- here
  return listed();
}
