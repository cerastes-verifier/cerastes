#include <cerastes.h>
#include <arpa/inet.h>
#define JOIN_(a, b) a##b
#define JOIN(a, b) JOIN_(a, b)
#define FIELD_NAME JOIN
#define to_htons(x) 1
#define to___bswap_16(x) 2
#define PORT 80
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return FIELD_NAME(to_, htons(PORT));
}
