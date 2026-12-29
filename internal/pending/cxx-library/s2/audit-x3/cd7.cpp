#include <cerastes.h>
#include <arpa/inet.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if 0
#elifdef htons
    return 2;
#else
    return 1;
#endif
}
