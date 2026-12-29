#include <cerastes.h>
#include <arpa/inet.h>
#include <stdint.h>
#ifndef HOST_TO_NET16
#define HOST_TO_NET16(x) htons(x)
#endif
#define PORT(n) HOST_TO_NET16(UINT16_C(n))
struct addr { uint16_t port; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct addr a = { PORT(80) };
    return a.port == a.port;
}
