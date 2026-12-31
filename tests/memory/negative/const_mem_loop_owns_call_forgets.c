// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_call.c
// Pins: a call in the body takes the half and does not restate `id`: the loop forgets it
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void touch(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  p->count = 0;
}

static void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    touch(c);
    i++;
  }
  CERASTES_CHECK(c->id == 1);  // <- here
}

int main(void)
{
  f(3);
  return 0;
}
