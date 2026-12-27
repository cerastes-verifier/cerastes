#include <cerastes.h>
#include <cstddef>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  int* p = NULL; return p == nullptr;
}
int main() { return f(1); }
