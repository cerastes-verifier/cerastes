// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: nobody hands `s` out, so the read-only result of the declared-only function is not `s` and keeps its value across a call that writes `s`
#include <cerastes.h>
#include <stddef.h>

const int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));

int where(int v)
{
  static int s = 0;
  int before = s;
  s = v;
  return before;
}

int use(void)
{
  const int* a = get();
  int x = *a;
  (void)where(1);
  CERASTES_CHECK(*a == x);
  return x < 0;
}
