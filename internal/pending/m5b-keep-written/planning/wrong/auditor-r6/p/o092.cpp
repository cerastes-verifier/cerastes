#include <cerastes.h>
int g(const char* p) { return 0; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return g("a" "b") + g(__FILE__);
}
int main() { return f(1); }
