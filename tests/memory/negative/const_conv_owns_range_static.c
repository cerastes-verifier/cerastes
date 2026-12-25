// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23, c++20
// twin: tests/memory/const_conv_owns.c
// Pins: `owns_range` over a pointer to `const` is accepted, but a `static const` array passed to it stays refused: a read-only block is not passed to what owns it (record 0075 item 11)
// Pre-registered from table T-C (il-analyst-v: check.cpp's read-only rules stay), before any run
#include <cerastes.h>
#include <stddef.h>

void set_first(const int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0] == 4)
{
  ((int *)a)[0] = 4;
}

static const int K[2] = {1, 2};

void f(void)
{
  set_first(K);  // <- here
}
