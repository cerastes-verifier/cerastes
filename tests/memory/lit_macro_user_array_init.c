// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal that a macro of the program's own file produces, as an array initializer (`char s[] = S;`, the shape char_reject_macro_user.c refused; that pin retires with this positive): the bytes and the size are those of the literal; the same macro used twice, and an initializer that is shorter than the array
// Pre-registered from record 0075 items 2 and 8 (question 637; Part A's array initializers share the written-literal test) (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#define S "abc"
int init(void)
    CERASTES_ENSURES(r, r == 0)
{
  char a[] = S;
  char b[6] = S;
  CERASTES_CHECK(sizeof(a) == 4 && sizeof(b) == 6);
  CERASTES_CHECK(a[0] == 97 && a[1] == 98 && a[2] == 99 && a[3] == 0);
  CERASTES_CHECK(b[2] == 99 && b[3] == 0 && b[5] == 0);
  return a[3] + b[4];
}
