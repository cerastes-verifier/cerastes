// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 11 (b): a function that names neither K nor `gp` reads K's element through `**pp`, by a lend of the share `main` holds
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int read_through(const int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp) && cerastes_reads(**pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && cerastes_reads(**pp) && r == **pp)
{
  return **pp;
}

int main(void)
{
  int a = read_through(&gp);
  CERASTES_CHECK(a == 1);
  return a - 1;
}
