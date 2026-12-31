// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array_only.c
// Pins: a store into an element of the `const` array through a cast in the body of the loop under `owns(*c)` over a structure with array members only
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
};

static void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct rec a = {{1, 2}};
  struct rec b = {{3, 4}};
  struct rec *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && (c == &a || c == &b) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&c->tag[1] = i;  // <- here
    c = &b;
    i++;
  }
}

int main(void)
{
  f(3);
  return 0;
}
