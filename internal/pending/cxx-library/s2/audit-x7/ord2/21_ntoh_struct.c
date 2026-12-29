#include <cerastes.h>
#include <arpa/inet.h>
#define RD(p, f) ntohs((p).f)
#define HDR(x) hdr_##x
struct h { uint16_t hdr_len; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct h v = { 1 };
    return v.HDR(len);
}
