// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/struct_array_loop_store.c
// Pins: record 0085 item 3: the loop stores the object the check asks about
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
    s.a[2] = 7;
    i = i + 1;
  }
  CERASTES_CHECK(s.a[2] == 3);  // <- here
  return s.n * 0 + t.n * 0;
}
