// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: a predicate that no annotation applies takes `&K`, while code takes `&K` (record 0078 item 4; an applied predicate with a value clause over `&K` is refused by the predicate reader's shape rules first)
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

const int K = 5;

CERASTES_PURE int deref(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

CERASTES_PREDICATE bool equals_k(int *q)
{
  return cerastes_owns_block(q) && deref(&K) == 5;  // <- here
}

int holder(void)
{
  const int *p = &K;
  return *p;
}

int main(void)
{
  return 0;
}
