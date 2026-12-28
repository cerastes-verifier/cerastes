#include <cerastes.h>
enum E { A, B = 5, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int a[2] = {B, C}; return a[0];
}
int main() { return f(1); }
