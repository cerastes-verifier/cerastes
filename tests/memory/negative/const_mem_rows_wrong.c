// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_rows.c
// Pins: the value of a cell of the second row
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct mat {
  const int m[2][2];
  int n;
};

int main(void)
{
  struct mat a = {{{1, 2}, {3, 4}}, 0};
  a.n = a.m[1][1] + a.m[0][0];
  CERASTES_CHECK(a.n == 5 && a.m[1][0] == 4);  // <- here
  if (a.n != 5 || a.m[1][0] != 3) {
    return 1;
  }
  return 0;  // end
}
