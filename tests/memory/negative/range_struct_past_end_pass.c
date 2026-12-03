// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): &p[n], one past the range, passed directly to a callee that has no atom on its parameter: the explicit row (permission: "passes `&p[n]`, which may point outside the structures this function holds") at the call; today an internal error, exit 3 (Silicon's own check of the callee's requires)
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

void pass_past(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(&p[n]);  // <- here
}
