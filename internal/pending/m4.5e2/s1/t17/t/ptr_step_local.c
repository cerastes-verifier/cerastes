// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 6: p++, ++p, p--, --p, p += i and p -= i on a pointer local that is a Viper variable, each read back through the stepped pointer; the postfix value is the old pointer (post_value: 1 + 2) and the prefix value the new one (pre_value: 2 + 2)
// Pre-registered from record 0065 item 6, before any run: verifies
#include <cerastes.h>

int inc_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q++;
  return *q;
}

int inc_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  ++q;
  return *q;
}

int dec_post(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  q--;
  return *q;
}

int dec_pre(void)
    CERASTES_ENSURES(r, r == 2)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  --q;
  return *q;
}

int add(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  q += 2;
  return *q;
}

int sub(void)
    CERASTES_ENSURES(r, r == 1)
{
  int a[3] = {1, 2, 3};
  int *q = a + 2;
  q -= 2;
  return *q;
}

int post_value(void)
    CERASTES_ENSURES(r, r == 3)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int *o = q++;
  return *o + *q;
}

int pre_value(void)
    CERASTES_ENSURES(r, r == 4)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int *o = ++q;
  return *o + *q;
}
