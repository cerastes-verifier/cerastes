#include <cerastes.h>
#include <arpa/inet.h>
#include <cstdint>
namespace net {
inline std::uint16_t hton16(std::uint16_t v) { return v; }
constexpr int port = 80;
}
#define TO_NET(x) htons(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
