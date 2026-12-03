// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): &p[n], one past the range, returned: the explicit row (permission: "returns `&p[n]`, which may point outside the structures this function holds") at the return; today an internal error, exit 3 ("the pointer a function returns is well-formed")
// Pre-registered from record 0065 item 11 (Part X), before any run: one permission at the return
#include <cerastes.h>

struct P {
  int x;
  int y;
};

struct P *past_end(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  return &p[n];  // <- here
}
