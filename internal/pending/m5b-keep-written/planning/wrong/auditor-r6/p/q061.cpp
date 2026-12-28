#include <cerastes.h>
enum Flags : unsigned { None = 0u, X = 1u << 0, Y = 1u << 1, Z = X | Y };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return (int)(None + X + Y + Z);
}
int main() { return f(1); }
