// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C): nobody hands a local out, so an `int`, a `char` and `int` members beside declared-only unsigned outputs of their widths refuse nothing, and no result is one of them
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
  unsigned* a = get_uint();
  unsigned char* b = get_uchar();
  n = 1;
  c = 1;
  s.k = 1;
  *a = 0u;
  *b = 0;
  CERASTES_CHECK(n == 1);
  CERASTES_CHECK(c == 1);
  CERASTES_CHECK(s.k == 1);
  return n != 1 || c != 1 || s.k != 1;
}
