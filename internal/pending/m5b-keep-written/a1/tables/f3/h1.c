#include <cerastes.h>
#include <netinet/ip.h>
enum E { A = 1, B = 2 };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
    return _Generic(((struct iphdr *)0)->ihl, unsigned int: B, default: A);
}
