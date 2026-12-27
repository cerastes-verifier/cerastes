#include <cstdlib>
#include <cerastes.h>
static_assert(sizeof(abs(1L)) == sizeof(int), "after <cstdlib> alone the global abs is the C one");
int f()
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
int main() { return f() - 1; }
