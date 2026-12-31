// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array_only_null.c
// Pins: `c` is null at the loop's entry and moved onto a local of the body: the back edge has no live object for `c`
// From record 0078 item 10, "A loop's written atom (Part W)", the sentence on structures with array members only (S15 session 7, audit W)
#include <cerastes.h>
#include <stddef.h>

struct arr {
  int a[2];
};

static void f(void)
{
  struct arr *c = NULL;
  int i = 0;
  CERASTES_INVARIANT((c == NULL || cerastes_owns(*c)) && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    struct arr u = {{7, 8}};
    c = &u;
    c->a[0] = 1;
    i++;
  }  // <- here
}

int main(void)
{
  f();
  return 0;
}
