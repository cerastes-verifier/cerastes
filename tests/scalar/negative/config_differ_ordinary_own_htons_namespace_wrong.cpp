// expect: error postcondition @ L22
// mode: c++20
// twin: tests/scalar/config_differ_ordinary_own_htons_namespace.cpp
// Pins: the twin of config_differ_ordinary_own_htons_namespace: the claim is false, so the accepted program is really verified as written.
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
    CERASTES_ENSURES(r, r == 1)
{
  return endian::htons(1);  // <- fails
}
