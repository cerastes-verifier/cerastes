// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure with an array member only: an inner loop leaves `c` at a local of the outer loop's body, and the body puts it back before the outer back edge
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
    c = &t;
    i++;
  }
}

int main(void)
{
  f();
  return 0;
}
