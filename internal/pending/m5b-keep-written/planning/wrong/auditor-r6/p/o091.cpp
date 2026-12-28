#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char* p = "h\u00e9llo"; return p[0];
}
int main() { return f(1); }
