// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_owns_local.c
// Pins: a store into `id` through a cast in the body of a local's loop under `owns(*c)`
// Pre-registered from record 0078 item 10 (clarified in session 6), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 10)
{
  struct item a = {1, 0};
  struct item *c = &a;
  int i = 0;
  CERASTES_INVARIANT(cerastes_owns(*c) && c == &a && 0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *(int *)&c->id = i;  // <- here
    i++;
  }
}

int main(void)
{
  f(3);
  return 0;
}
