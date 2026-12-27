// expect: error permission @ L31
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_chain.c
// Pins: a callee keeps a share of the block; the holder's next call needs the share of the block
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 4;

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int inner(void)
    CERASTES_ENSURES(r, r == 4)
{
  return get(&K);
}

int main(void)
{
  keep(&K);
  int b = inner();  // <- here
  (void)b;
  return 0;
}
