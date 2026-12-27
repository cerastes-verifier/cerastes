#include <cerastes.h>
constexpr int kSize = 4;
constexpr int kTable[kSize] = {1, 2, 3, 4};
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 5)
{
  int s = 0; s += kTable[0]; s += kTable[kSize - 1]; return s;
}
int main() { return f(1) == 5 ? 0 : 1; }
