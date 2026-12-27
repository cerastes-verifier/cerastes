// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: a lemma whose contract takes `&K` as a `pure` argument: refused because a `pure` function's pointer argument cannot be the address of a cell (as for a mutable `static int K`), not by the read-only rule
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

CERASTES_PURE int deref(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

CERASTES_LEMMA(void k_lemma(void)
    CERASTES_REQUIRES(deref(&K) == 5)  // <- here
    CERASTES_ENSURES(true)
{
})

int main(void)
{
  return 0;
}
