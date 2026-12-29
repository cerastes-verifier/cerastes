#include <cerastes.h>
#include <arpa/inet.h>
#include <stdint.h>
uint16_t ntohs(uint16_t x) CERASTES_ENSURES(r, r >= 0);
struct h { uint16_t h_len; };
#define ID(x) (x)
#define HDR(p, f) (p.h_##f)
static int f(struct h v) { return ID(ntohs(HDR(v, len))) >= 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
