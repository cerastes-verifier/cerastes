// expect: error check @ L24
// twin: tests/memory/compiler_knows_near.cpp
// Pins: 0076 item 8, question 839: the twin of compiler_knows_near.cpp: the mangled names that stay accepted are still verified.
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
  CERASTES_CHECK(a == 4);  // <- here
  return a == -2 ? 0 : 1;
}
