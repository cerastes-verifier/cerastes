#include <cerastes.h>
int g(int* p = nullptr) { return p == nullptr ? 1 : 0; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g();
}
int main() { return f(1); }
