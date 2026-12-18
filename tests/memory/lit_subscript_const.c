// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal subscripted at constant indices ("abc"[1]; the front end folds no subscript of a literal, P93 (a)): the bytes and the terminator (the locals are used in the return: the C++ front end warns #550-D for a variable only cast to void)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int second(void)
    CERASTES_ENSURES(r, r == 98)
{
  return "abc"[1];
}

int terminator(void)
    CERASTES_ENSURES(r, r == 0)
{
  return "abc"[3];
}

int checks(void)
    CERASTES_ENSURES(r, r == 3)
{
  char first = "abc"[0];
  char third = "abc"[2];
  CERASTES_CHECK(first == 'a' && third == 'c');
  return first == 'a' && third == 'c' ? 3 : 0;
}
