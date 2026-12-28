#include <stdlib.h>
#include <netinet/ip.h>
#include <cerastes.h>
int main(void) CERASTES_ENSURES(r, r == 0)
{
    long* p = (long*)malloc(sizeof(_Generic(((struct iphdr *)0)->ihl, unsigned int: (long)0, default: (int)0)));
    if (p == 0)
    {
        return 0;
    }
    *p = 1;
    free(p);
    return 0;
}
