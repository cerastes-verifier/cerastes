// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_struct_past_end.c
// Pins: 0065 item 11 (question 343, Part X): &p[n] passed to a range callee with count 0: owns_range(q, 0) holds no slot, but the structure pointer must still be well-formed; the new row fails at the call (today: one false error, record 0064 item 7)
// Pre-registered from record 0065 item 11 (Part X), before any run: one permission at the call. UNSURE: whether the callee's own rows add a second error at the same line (the row of a count-0 range on the callee's side, today's one false error)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void none(struct P *q, int m)
    CERASTES_REQUIRES(cerastes_owns_range(q, m) && m == 0)
    CERASTES_ENSURES(cerastes_owns_range(q, m))
{
  (void)q;
  (void)m;
}

void pass_zero(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  none(&p[n], 0);  // <- here
}
