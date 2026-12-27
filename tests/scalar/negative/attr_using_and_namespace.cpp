// expect: rejected cerastes-unrecognized_attribute @ L31
// expect: rejected cerastes-unrecognized_attribute @ L32
// expect: rejected cerastes-unrecognized_attribute @ L34
// expect: frontend-warning wrong_entity_for_attribute @ L24
// expect: frontend-warning wrong_entity_for_attribute @ L25
// expect: frontend-warning wrong_entity_for_attribute @ L27
// mode: c++20
// twin: tests/scalar/attr_allowed_ok_cpp.cpp
// Pins: 0011, the amendment, (b) "accepted, not only seen": the IL keeps the attribute of a `using` declaration, a `using` directive and a namespace, and the encoder never visits those entries, so none may answer for its event. The `[[maybe_unused]]` lines are accepted by name (a)
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

namespace N
{
int y = 0;
int z = 0;
}

namespace N2
{
int w = 0;
}

[[maybe_unused]] using N::z;
[[maybe_unused]] using namespace N2;

namespace [[maybe_unused]] M2
{
}

[[omp::directive(parallel)]] using N::y;
[[omp::directive(parallel)]] using namespace N;

namespace [[omp::directive(parallel)]] M
{
}

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
