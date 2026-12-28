// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C6, question 2034: the refusal is of the four words `__real__`, `__real`, `__imag__` and `__imag` as written words: a longer identifier and a word in a comment or a string are accepted
#include <cerastes.h>

int f(int n)
    CERASTES_ENSURES(r, r == n)
{
  // a comment may say __real__ and __imag__
  int my__real__ = n;
  int __realm_of = my__real__;
  return __realm_of;
}
