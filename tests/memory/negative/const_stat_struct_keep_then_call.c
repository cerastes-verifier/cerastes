// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: a callee keeps a share of one member; the next call of a holder needs the whole share
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int inner(void)
    CERASTES_ENSURES(r, r == 3)
{
  return P.x;
}

int main(void)
{
  keep(&P.y);
  int b = inner();  // <- here
  (void)b;
  return 0;
}
