// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: strcmp called from a function that takes two string parameters (question 617's shape), with two different const arrays at the call site: a result of 0 would imply equal lengths, so the result is not 0 (a const array and a literal beside it in the same unit; expected 40 to 70 s)
// Pre-registered from record 0075 items 6 (iii), 11 (c) and 14 (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <string.h>
static const char A[] = "abc";
static const char B[] = "de";

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r != 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);
}

int different(void)
    CERASTES_ENSURES(r, r != 0)
{
  return cmp_strings(A, B);
}
