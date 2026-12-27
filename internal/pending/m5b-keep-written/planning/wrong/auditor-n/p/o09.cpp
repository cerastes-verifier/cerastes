#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int a[4] = {1}; bool b {}; int z {}; int* p {}; char c {}; return p == nullptr && !b && z == 0 && c == 0 ? a[0] : 0;
}
int main() { return f(1) == 1 ? 0 : 1; }
