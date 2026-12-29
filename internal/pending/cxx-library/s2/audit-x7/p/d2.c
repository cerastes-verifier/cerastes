#include <cerastes.h>
#include <ctype.h>
#define X toupper
#define H ID(defined X)
#define ID(x) x
#if H
#define V 2
#else
#define V 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return V;
}
