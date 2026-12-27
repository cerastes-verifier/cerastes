// expect: error permission @ L23
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: a callee keeps a share of one member of the block: the holder cannot give the block back at its `return`
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

// Another unit defines it: it keeps the share it is given.
void keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int holder(void)
{
  keep(&P.y);
  return 0;  // <- here
}

int main(void)
{
  return 0;
}
