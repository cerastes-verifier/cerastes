#include <cerastes.h>
template<typename T, int K> struct B { T a[K]; int n; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  B<int, 3> b = B<int, 3>{}; return b.a[0] + b.n;
}
int main() { return f(1); }
