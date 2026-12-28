// expect: error invariant-preserved @ L25
// mode: c23, c++20
// twin: tests/memory/const_mem_loop_call_kept.c
// Pins: without the callee's equality the invariant about `id` is not preserved
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

static void clear(struct item *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && p->count == 0)
{
  p->count = 0;
}

int main(void)
{
  struct item s = {1, 5};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && s.id == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    clear(&s);
    i++;
  }
  CERASTES_CHECK(s.id == 1);
  return s.count > 100;  // end
}
