#include <cerastes.h>
#include <arpa/inet.h>
#include <stdint.h>
uint16_t ntohs(uint16_t x) CERASTES_ENSURES(r, r >= 0);
struct h { uint16_t h_len; };
#define HDR(p, f) (p.h_##f)
#define GETTER(f) static int get_##f(struct h v) { return ntohs(HDR(v, f)); }
GETTER(len)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
