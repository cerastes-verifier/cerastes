#include <cerastes.h>
#include <arpa/inet.h>
int htons(long x)
    CERASTES_REQUIRES(x >= 0 && x < 100)
    CERASTES_ENSURES(r, r == x + 1);
int main()
    CERASTES_ENSURES(r, r == 4)
{
    return htons(3L);
}
