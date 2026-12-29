#include <cerastes.h>
#include <stdint.h>
#include <arpa/inet.h>
#ifndef htonll
#define htonll(x) ((1 == htonl(1)) ? (x) : (((uint64_t)htonl((x) & 0xFFFFFFFF) << 32) | htonl((x) >> 32)))
#endif
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#define LE 1
#endif
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return LE;
}
