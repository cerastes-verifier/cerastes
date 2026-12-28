#include <cerastes.h>
#include <cstdlib>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  int* p = (int*)std::malloc(sizeof(int)); if (p == nullptr) { return 1; } *p = 1; int r = *p; std::free(p); return r;
}
int main() { return f(1) == 1 ? 0 : 1; }
