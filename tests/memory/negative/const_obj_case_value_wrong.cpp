// expect: error postcondition @ L23
// mode: c++20
// twin: tests/memory/const_obj_case_value.cpp
// Pins: a `case` on a frozen local's value returns what the pointer to it reads, not 0
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int pick(int a)
    CERASTES_ENSURES(r, r == 0)
{
  const int k = 5;
  const int *q = &k;
  switch (a) {
  case k:
    return get(q);  // <- here
  default:
    return 0;
  }
}
