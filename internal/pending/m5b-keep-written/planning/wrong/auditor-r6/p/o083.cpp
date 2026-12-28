#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int* p = new int[3](); int r = p[0]; delete[] p; return r;
}
int main() { return f(1); }
