#include <cerastes.h>
#include <arpa/inet.h>
#include <stdint.h>
uint16_t ntohs(uint16_t x) CERASTES_ENSURES(r, r >= 0);
struct h { uint16_t h_len; uint16_t h_port; };
#define HDR(p, f) (p.h_##f)
#define HDR16(p, f) ntohs(p.h_##f)
static int f(struct h v) { return HDR16(v, len) >= 0 && ntohs(HDR(v, port)) >= 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
