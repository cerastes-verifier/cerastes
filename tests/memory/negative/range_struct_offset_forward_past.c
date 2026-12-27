// expect: error permission @ L26
// mode: c23, c++20
// twin: tests/memory/range_struct_offset_forward.c
// Pins: record 0081 item 4 (order D): forwarding the tail of the function's own range of structures, one element past what it owns (`n - k + 1`): one `permission` at the call, the marked row of the first leaf, "(the member `x` of every element)"; before order D the shape row and that row were two errors with different texts (question 242)
// Pre-registered from the M4.5e1f plan section 4 (Part D), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

void touch(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)p;
  (void)n;
}

void forward_tail(struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= k && k < n && n < 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  touch(&p[k], n - k + 1); // <- here
}
