#include <cerastes.h>
#include <ctype.h>
#define HAVE(x) defined(x)
#define USE_FAST HAVE(toupper)
int idx(int c)
    CERASTES_REQUIRES(c >= 0 && c < 4)
{
    static const int t[4] = {1, 2, 3, 4};
#if USE_FAST
    return t[c + 1];
#else
    return t[c];
#endif
}
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
    return idx(3) == 0 ? 0 : 0;
}
