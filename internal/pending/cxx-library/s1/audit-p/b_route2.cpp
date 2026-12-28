#include <version>
#undef _GLIBCXX_HOSTED
#undef _GLIBCXX_USE_C99_STDLIB
#include <cstdlib>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 1)
{
#ifdef RAND_MAX
    return 1;
#else
    return 2;
#endif
}
int main() { return f(); }
