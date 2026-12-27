// expect: rejected cerastes-unrecognized_attribute @ L12
// expect: rejected cerastes-unrecognized_attribute @ L16
// expect: rejected cerastes-unrecognized_attribute @ L21
// expect: rejected cerastes-unrecognized_attribute @ L26
// expect: rejected cerastes-unrecognized_attribute @ L29
// mode: c++20
// twin: tests/scalar/attr_allowed_ok_cpp.cpp
// Pins: 0011, the amendment: an attribute-declaration at file, namespace, unnamed namespace and linkage scope is dropped by the front end (warning #2803, which verify suppresses, is the only trace), so no user would see it
// Pre-registered from record 0011 (the amendment of 2026-12-26) and table T-A before the code
#include <cerastes.h>

[[omp::directive(parallel)]];

namespace N
{
[[omp::directive(parallel)]];
}

namespace
{
[[omp::directive(parallel)]];
}

extern "C"
{
[[omp::directive(parallel)]];
}

extern "C" [[omp::directive(parallel)]];

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
