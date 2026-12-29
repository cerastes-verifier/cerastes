#include <cerastes.h>
#include <ctype.h>
#define ID(x) x
#define X toupper
#if ID(defined(X))
#define V 2
#else
#define V 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return V;
}
