#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 51)
{
  int s = 0; for (int i = 0; i < 1; ++i) { s = 1'000; } return n == 1 ? 0b101 + 017 + 0x1F : s;
}
int main() { return f(1) == 51 ? 0 : 1; }
