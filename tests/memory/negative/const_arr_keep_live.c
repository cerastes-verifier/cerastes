// expect: error permission @ L25
// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: a callee keeps the liveness share alone of a static array of structures and of a matrix: a block has one liveness row
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};
static const int M[2][2] = {{1, 2}, {3, 4}};

// Another unit defines it: it keeps the liveness share it is given.
void watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p));

int holder(void)
{
  watch(&T[1].x);
  return 0;  // <- here
}

int rows(void)
{
  watch(&M[1][0]);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
