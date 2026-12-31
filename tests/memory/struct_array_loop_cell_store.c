// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule A: a loop that writes only the cell s.n keeps s.a
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

int main(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0;
}
