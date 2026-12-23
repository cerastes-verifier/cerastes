// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_ext_reads_no_output.c
// Pins: record 0076 item 8: a `reads` output hands a local out as an `owns` one does (`cov_of` covers it by `owns(s)`): the declared-only function's `reads` result may be `s`, which `where` writes; a proof of this line is a wrong program verified
#include <cerastes.h>
#include <stddef.h>

const int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));

const int* where(int v)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r))
{
  static int s = 0;
  s = v;
  return &s;
}

int use(void)
{
  const int* a = get();
  int x = *a;
  (void)where(1);
  CERASTES_CHECK(*a == x);  // <- here
  return x < 0;
}
