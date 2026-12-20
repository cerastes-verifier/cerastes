// expect: rejected cerastes-unsupported_type @ L9
// twin: tests/vlibc/string_cxx_memcmp.cpp
// Pins: 0075 item 13 (B1 of Audit V1, C++): the program's own `extern "C"` redeclaration of `memcmp` with `__restrict__` parameters is refused at the declaration (`unsupported_type`: a restrict-qualified pointer, the C++ rule of 0064 item 19), as before the library read `restrict`; spelled `__restrict__` because xnu's `<sys/cdefs.h>` defines `__restrict` as nothing in C++, so on macOS a `__restrict` program has no `restrict` (answer 660)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of B1 (audit c15): unsupported_type at the declaration [the v1c build's probe: type `const void * (a restrict-qualified pointer)` is not supported]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

extern "C" int memcmp(const void *__restrict__ a, const void *__restrict__ b, std::size_t n);  // <- here

int g(const char *d, std::size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0)
{
  return std::memcmp(d, d, n);
}
