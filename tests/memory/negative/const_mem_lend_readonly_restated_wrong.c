// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_readonly_restated.c
// Pins: the block keeps its own value
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>

struct allc {
  const int a;
  const int b;
};

static const struct allc g = {1, 2};

static void f(struct allc *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->a == cerastes_old(p->a) && p->b == cerastes_old(p->b))
{
  (void)p;
}

int main(void)
{
  struct allc *p = (struct allc *)&g;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    f(p);
    i++;
  }
  CERASTES_CHECK(p->b == 1);  // <- here
  return 0;  // end
}
