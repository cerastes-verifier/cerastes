// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0064 items 6 and 16 (Part E): a designated list for a matrix member (`.m = {{...}}`), local and global: the listed
// cells have their values, and a row or a cell that the list leaves out is zero
// Pre-registered before any run (M4.8 session 1, pairs): verifies
#include <cerastes.h>

struct grid {
  int n;
  int m[2][3];
};

static struct grid gg = {.n = 7, .m = {{1, 2}, {4}}};

int local_list(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct grid s = {.n = 5, .m = {{1, 2, 3}, {4}}};
  CERASTES_CHECK(s.n == 5 && s.m[0][0] == 1 && s.m[0][2] == 3 && s.m[1][0] == 4);
  CERASTES_CHECK(s.m[1][1] == 0 && s.m[1][2] == 0);
  struct grid t = {.n = 0, .m = {{9}}};
  CERASTES_CHECK(t.n == 0 && t.m[0][0] == 9 && t.m[0][1] == 0 && t.m[1][2] == 0);
  return (s.m[0][0] - 1) + (t.m[0][0] - 9);
}

int main(void)
{
  CERASTES_CHECK(gg.n == 7 && gg.m[0][0] == 1 && gg.m[0][1] == 2 && gg.m[1][0] == 4);
  CERASTES_CHECK(gg.m[0][2] == 0 && gg.m[1][1] == 0 && gg.m[1][2] == 0);
  return local_list() + gg.n - 7;
}
