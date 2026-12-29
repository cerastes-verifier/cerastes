#include <cerastes.h>
#include <arpa/inet.h>
#ifndef htons
#define htons(x) (x)
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
