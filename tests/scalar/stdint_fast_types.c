// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2027: the fast integer types and limits of `<stdint.h>` stay accepted. Their widths differ between gcc 16 and the front end, so no claim here
// depends on the width, only on what both guarantee (16 and 32 bits at least). The twin claims a wrong value.
#include <stdint.h>
#include <cerastes.h>

int a_fast_object(void)
    CERASTES_ENSURES(r, r == 1000)
{
  int_fast16_t x = 1000;
  return (int)x;
}

int a_fast_limit(void)
    CERASTES_ENSURES(r, r == 1)
{
  return INT_FAST16_MAX >= 32767;
}

int the_other_fast_types(void)
    CERASTES_ENSURES(r, r == 3)
{
  int_fast32_t a = 1;
  uint_fast16_t b = 1U;
  uint_fast32_t c = 1U;
  return (int)a + (int)b + (int)c;
}
