#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr unsigned char a[] = {0, 255, 0x10, 'a'}; return a[1];
}
int main() { return f(1); }
