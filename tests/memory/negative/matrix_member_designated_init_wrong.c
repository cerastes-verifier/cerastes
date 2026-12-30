// expect: error check @ L21
// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/matrix_member_designated_init.c
// Pins: 0064 items 6 and 16: the cell that a designated list leaves out is zero, not the next listed value: the row's
// second element is claimed to hold 4, the first element of the second row (a flattened reading of the list), for the
// local list and for the global one
// Pre-registered before any run (M4.8 session 1, pairs): two errors, `check` at each marked line
#include <cerastes.h>

struct grid {
  int n;
  int m[2][3];
};

static struct grid gg = {.n = 7, .m = {{1, 2}, {4}}};

int local_list(void)
{
  struct grid s = {.n = 5, .m = {{1, 2}, {4}}};
  CERASTES_CHECK(s.m[0][2] == 4);  // <- here
  return s.m[0][0];
}

int main(void)
{
  CERASTES_CHECK(gg.m[0][2] == 4);  // <- here
  return gg.m[0][0];
}
