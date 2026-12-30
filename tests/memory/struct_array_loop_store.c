// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule A: a loop that stores t.a[2] keeps s.a, another named object
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

int main(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  struct S t = {{0}, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    t.a[2] = 7;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);
  return s.n * 0 + t.n * 0;
}
