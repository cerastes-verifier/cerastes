// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715): the trusted `ensures` names the functions the result may be; either is not null, so it is called without a test
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

typedef int (*unop)(int);

unop get(void)
    CERASTES_ENSURES(r, r == inc || r == dec);

int use(void)
{
  unop p = get();
  CERASTES_CHECK(p == inc || p == dec);
  return p(1);
}
