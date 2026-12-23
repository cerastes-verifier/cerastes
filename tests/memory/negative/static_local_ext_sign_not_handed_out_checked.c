// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_not_handed_out.c
// Pins: record 0076 item 8: the declared-only function carries `n`'s atom, so the value set before its call is unknown after it
#include <cerastes.h>
#include <stddef.h>

struct st
{
  int k;
  int m;
};

unsigned* get_uint(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unsigned char* get_uchar(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int use(void)
{
  static int n;
  static char c;
  static struct st s;
  n = 1;
  unsigned* a = get_uint();
  CERASTES_CHECK(n == 1);  // <- here
  c = 1;
  s.k = 1;
  return *a > 0u || n != 1 || c != 1 || s.k != 1;
}
