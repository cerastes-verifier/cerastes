// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array.c
// Pins: a mutable array member of an object that is `const` as a whole: `owns(*c)` asks it whole, which nobody holds (audit WL2, F3: a fault that only the lint saw)
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7, audit)
#include <cerastes.h>
#include <stddef.h>

struct two {
  const int tag[2];
  int m[2];
};

void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
{
  const struct two a = {{1, 2}, {3, 4}};
  const struct two *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (c != NULL) {
      i++;
    }
  }
}
