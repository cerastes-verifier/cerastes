#define _GLIBCXX_CSTDLIB
#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1)
{
#ifdef EXIT_FAILURE
    return 1;
#else
    return 2;
#endif
}
int main() { return f(); }
