#include <cerastes.h>
enum E { A = 0, B = 0x10, C = 1u, D = sizeof(int), F = -1, G = (3) };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  return A + B + C + D + F + G;
}
int main() { return f(1); }
