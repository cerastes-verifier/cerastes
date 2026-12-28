#include "nx.h"
extern "C" int abs(int);
int foo(const char*) noexcept(noexcept(abs(1)));
int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  char a[1] = {5};
  decltype(&foo) q = nullptr;
  return a[pick(q) - 1];
}
int main() { return f() == 5 ? 0 : 1; }
