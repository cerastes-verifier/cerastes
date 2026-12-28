#include <cstdlib>
#include <cerastes.h>
long f(long x) CERASTES_ENSURES(r, r >= 0)
{
    return std::abs(x);
}
int main() { return 0; }
