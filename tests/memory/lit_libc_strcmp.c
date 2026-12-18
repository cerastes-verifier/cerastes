// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: strcmp called from a function that takes two string parameters (the shape that keeps the run short: question 617), with two literals of different lengths: a result of 0 would imply equal lengths, so the result is not 0
// Pre-registered from record 0075 items 6 (i), 10 and 14 (Part C1), before any run: verifies in both modes [expected 40 to 70 s: strcmp over two string parameters]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int different(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings("abc", "de");
}
