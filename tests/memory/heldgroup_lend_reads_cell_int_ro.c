// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668 (read-only global, the field of the cell is the array's): a `reads(*p)` int cell lent to a callee beside `static const int K[2]`
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

static const int K[2] = {1, 2};

int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int f(int *p, int i)
    CERASTES_REQUIRES(0 <= i && i < 2 && cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  (void)K[i];
  int v = get(p);
  CERASTES_CHECK(v == *p);
  return v;
}

int main(void)
{
  return 0;
}
