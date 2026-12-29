// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (6), ordinary code that the rule accepts: a `htons` of the program's own namespace, `endian::htons`, where no network header is read.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <cstdint>

namespace endian
{
inline std::uint16_t htons(std::uint16_t v)
    CERASTES_REQUIRES(v < 256)
    CERASTES_ENSURES(r, r == v * 256)
{
  return static_cast<std::uint16_t>(v * 256);
}
}

int main()
    CERASTES_ENSURES(r, r == 256)
{
  return endian::htons(1);  // <- fails
}
