// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a structure with an array member only: `c` is null at the loop's entry and moved onto a local that outlives the loop
// From record 0078 item 10, "A loop's written atom (Part W)", the sentence on structures with array members only (S15 session 7, audit W)
#include <cerastes.h>
#include <stddef.h>

struct arr {
  int a[2];
};

static void f(void)
{
  struct arr t = {{5, 6}};
  struct arr *c = NULL;
  int i = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns(*c)) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    c = &t;
    c->a[0] = 1;
    i++;
  }
}

int main(void)
{
  f();
  return 0;
}
