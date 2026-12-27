#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr char a[] = {'a', 0, '\0', 98}; return a[1];
}
int main() { return f(1); }
