// expect: error permission @ L23
// expect: error permission @ L36
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_array.c
// Pins: a store into a `const` array member through a cast in the body of a local's and of a parameter's loop
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[2];
  long n;
};

static void of_param(struct rec *p, int n)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= n && n <= 10)
    CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*p) && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&p->tag[1] = i;  // <- here
    i++;
  }
}

int main(void)
{
  struct rec a = {{5, 6}, 0};
  struct rec *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    *(int *)&c->tag[0] = i;  // <- here
    i++;
  }
  of_param(&a, 3);
  return a.tag[1] > 0 ? 0 : 1;
}
