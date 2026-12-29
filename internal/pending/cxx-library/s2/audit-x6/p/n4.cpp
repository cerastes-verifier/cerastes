#include <cerastes.h>
#include <cstdint>
namespace endian {
inline std::uint16_t htons(std::uint16_t v)
{
    return static_cast<std::uint16_t>((v << 8) | (v >> 8));
}
}
int main()
    CERASTES_ENSURES(r, r == 1)
{
    
    return 1;
}
