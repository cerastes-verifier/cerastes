// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7 (question 841): a header's `static const` array of structures: the file's own contract and code read its members, and its element address is lent for reading
// Pre-registered from record 0078 item 7 (Part A), before any run
#include "headers/const_arr_header.h"

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int measure(void)
{
  return 5;
}

static int holder(void)
    CERASTES_ENSURES(r, r == htab[1].hi)
{
  return get(&htab[1].hi);
}

int main(void)
{
  int r = measure();
  int v = holder();
  CERASTES_CHECK(r <= 10 && v == 4 && htab[0].lo == 1);
  return (r - r) + (v - 4);
}
