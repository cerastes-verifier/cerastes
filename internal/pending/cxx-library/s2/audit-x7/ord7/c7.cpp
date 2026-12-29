#include <cerastes.h>
#include <cassert>
#include <arpa/inet.h>
#include <cstdint>
struct h { std::uint16_t h_len; };
#define HDR(p, f) (p.h_##f)
#define TEST(s, n) static int s##_##n()
extern "C" std::uint16_t ntohs(std::uint16_t x) CERASTES_ENSURES(r, r >= 0);
TEST(net, order) { h v { 3 }; return ntohs(HDR(v, len)) >= 0 ? 1 : 0; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
