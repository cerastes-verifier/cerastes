// expect: verified
// expect: native-ok
// Pins: 0076 item 8, question 836: in C++ a name reserved for the compiler is accepted where the compilers mangle it, so that
// the symbol is not the name: a function with C++ external linkage (of a namespace too), a variable of a namespace.
#include <cerastes.h>

namespace n {
int __v = 1;

int __first(int x)
  CERASTES_ENSURES(r, r == x)
{
  return x;
}
}

int __second(int x)
  CERASTES_ENSURES(r, r == x)
{
  return x;
}

int main()
{
  int a = n::__first(1) + __second(2);
  CERASTES_CHECK(a == 3);
  return a == 3 ? 0 : 1;
}
