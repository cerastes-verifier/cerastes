#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  /* héllo 世 */ constexpr int x = 5; const char* p = "é"; constexpr int y = 7; return x + y;
}
int main() { return f(1); }
