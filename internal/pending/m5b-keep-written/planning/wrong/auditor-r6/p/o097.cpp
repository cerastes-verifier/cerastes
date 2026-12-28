#include <cerastes.h>
static int k; int m = 0; int q{}; int* gp = nullptr;
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  k = 3; return k;
}
int main() { return f(1); }
