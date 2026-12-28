#include <cerastes.h>
#include <ctype.h>
#define D(x) defined(x)
#define N toupper
#define HAS D(N)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if HAS
    return 2;
#else
    return 1;
#endif
}
