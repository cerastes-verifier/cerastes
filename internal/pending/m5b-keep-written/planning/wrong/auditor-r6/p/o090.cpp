#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char* p = "a\tb\"c"; return p[1];
}
int main() { return f(1); }
