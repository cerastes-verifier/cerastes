#include <netinet/ip.h>
#include <cerastes.h>
long f(void) CERASTES_ENSURES(r, r == 2147483648)
{
    __typeof__(_Generic(((struct iphdr *)0)->ihl, unsigned int: (long)0, default: (int)0)) v = 2147483647;
    v = v + 1;
    return v;
}
int main(void) { return f() == 2147483648 ? 0 : 1; }
