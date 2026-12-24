// expect: verified
// expect: native-ok
// Pins: 0076 item 8, question 838: in C++ a function or a variable of a namespace, and an overload of the global namespace, have
// mangled names, so none of them replaces a function of the C library.
#include <cerastes.h>

int memmove(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

namespace n
{
const int strlen = 3;

int memcpy(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
}  // namespace n

int main()
{
  int a = memmove(2) + n::memcpy(1) + n::strlen;
  CERASTES_CHECK(a == 6);
  return a == 6 ? 0 : 1;
}
