#include <cerastes.h>
#include <ctype.h>
#undef toupper
#ifndef toupper
#define V 1
#else
#define V 2
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return V;
}
