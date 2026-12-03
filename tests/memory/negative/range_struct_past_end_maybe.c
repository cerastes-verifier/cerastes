// expect: error permission @ L24
// expect: error permission @ L32
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): the twin of range_struct_past_end.c's pass_at and at with i < n weakened to i <= n: &p[i] may then be one past the range (i == n), so the structure pointer may not be well-formed (record 0064 item 7's shape "&p[i] with i only known to be in [0, n]"); the row fails at the call and at the return, one function each (the old behaviour of both: an internal error, exit 3)
// Pre-registered from record 0065 item 11 (Part X), before any run: permission at the call and at the return. UNSURE: the category of the row (the plan says permission) and whether a failure at the call hides the failure of the same function's closing brace (each function ends after the row, so I expect one error each)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void sink(struct P *)
{
  (void)0;
}

void pass_maybe(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(&p[i]);  // <- here
}

struct P *at_maybe(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  return &p[i];  // <- here
}
