// expect: rejected cerastes-unsupported_expression @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: `&K` lent to an `owns` parameter: a read-only block is not passed to what owns it (record 0075 item 11)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

void take(const int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int main(void)
{
  take(&K);  // <- here
  return 0;
}
