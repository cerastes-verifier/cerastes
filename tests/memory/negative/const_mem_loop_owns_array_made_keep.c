// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array_made.c
// Pins: a callee of the body keeps the permission to an object with a `const` array member that no automatic place holds: the back edge does not hold it
// From record 0078 item 10, "A loop's written atom (Part W)" (S15 session 7, audit)
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
  long n;
};

// Another unit defines it.
struct rec *make(void)
    CERASTES_ENSURES(r, cerastes_owns(*r));

static void eat(struct rec *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  p->n = 1;
}

void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 9)
{
  struct rec *c = make();
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    eat(c);
    i++;
  }  // <- here
}
