// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array_only_inner.c
// Pins: an inner loop leaves `c` at a local of the outer loop's body, whose clause has the atom: the outer back edge has no live object for `c`
// From record 0078 item 10, "A loop's written atom (Part W)", the sentence on structures with array members only (S15 session 7, audit W)
#include <cerastes.h>
#include <stddef.h>

struct arr {
  int a[2];
};

static void f(void)
{
  struct arr t = {{5, 6}};
  struct arr *c = &t;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct arr u = {{7, 8}};
    int j = 0;
    CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= j && j <= 2)
    CERASTES_DECREASES(2 - j)
    while (j < 2) {
      c = &u;
      j++;
    }
    c->a[0] = 1;
    i++;
  }  // <- here
}

int main(void)
{
  f();
  return 0;
}
