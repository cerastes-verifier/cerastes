// expect: error postcondition @ L27
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_chain.c
// Pins: the bottom holder's value comes up the chain: `middle` claimed to give 6 fails
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 4;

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

int middle(void)
    CERASTES_ENSURES(r, r == 6)
{
  return inner() + 1;  // <- here
}

int main(void)
{
  return 0;
}
