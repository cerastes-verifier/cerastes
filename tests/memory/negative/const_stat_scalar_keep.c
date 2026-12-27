// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: a callee keeps a share of the block: the holder cannot give its share back at its `return`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int holder(void)
{
  keep(&K);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
