// expect: error permission @ L24
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): &p[n] copied into a local and the local passed to a callee with no atom on its parameter: the row is at the call, not where the pointer is formed (forming a one-past address is accepted); today an internal error, exit 3
// Pre-registered from record 0065 item 11 (Part X), before any run: one permission at the call
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void sink(struct P *)
{
  (void)0;
}

void pass_copy(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  struct P *q = &p[n];
  sink(q);  // <- here
}
