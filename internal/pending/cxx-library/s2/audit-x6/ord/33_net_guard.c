#include <cerastes.h>
#include <arpa/inet.h>
#ifndef HTONS_CONST
#define HTONS_CONST(x) htons(x)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
