// expect: verified
// expect: native-ok
// Pins: 0076 item 8, question 839: in C++ a function of the global namespace or of another one has a mangled name, so its
// definition is not the built-in one and replaces nothing.
#include <cerastes.h>

int abs(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

namespace n
{
int isalpha(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
}  // namespace n

int main()
{
  int a = abs(-3) + n::isalpha(1);
  CERASTES_CHECK(a == -2);
  return a == -2 ? 0 : 1;
}
