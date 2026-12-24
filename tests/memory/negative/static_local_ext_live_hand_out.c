// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/static_local_ext_formal_no_output.c
// Pins: record 0076 item 8: a `live` output hands a local out too (`cov_of` covers it): the result of the declared-only function may be `s`
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, cerastes_live(r))
{
  static int s = 0;
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  int* b = get();
  CERASTES_CHECK(*a == 1);  // <- here
  (void)b;
  return 0;
}
