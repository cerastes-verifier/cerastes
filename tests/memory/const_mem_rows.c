// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` array member of rows, frozen as item 7's rows are
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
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
  CERASTES_CHECK(a.n == 5 && a.m[1][0] == 3);
  if (a.n != 5 || a.m[1][0] != 3) {
    return 1;
  }
  return 0;  // end
}
