// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/loop_keep_named_objects.c
// Pins: record 0085 item 3: the spared place is written in a nested loop
#include <cerastes.h>
#include <stddef.h>

struct S {
  int a[4];
  int n;
};

int f(void)
{
  struct S s = {{1, 2, 3, 4}, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s.n = i;
    int j = 0;
    CERASTES_INVARIANT(0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      s.a[2] = 7;
      j = j + 1;
    }
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);  // <- here
  return s.a[0] * 0 + s.n * 0;
}

int main(void)
{
  return f();
}
