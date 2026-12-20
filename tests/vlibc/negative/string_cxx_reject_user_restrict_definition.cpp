// expect: rejected cerastes-unsupported_type @ L9
// twin: tests/vlibc/string_cxx_memcpy.cpp
// Pins: 0075 item 13 (S2 of Audit V1, C++): a user's own routine defined with `__restrict__` parameters beside `<cstring>` is refused at the definition (`unsupported_type`: a restrict-qualified pointer); spelled `__restrict__` because xnu's `<sys/cdefs.h>` defines `__restrict` as nothing in C++, so on macOS a `__restrict` program has no `restrict` (answer 660)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered: unsupported_type at the definition [the audit's probe c09]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

void h(char *__restrict__ d, const char *__restrict__ s, std::size_t n)  // <- here
    CERASTES_REQUIRES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n))
    CERASTES_ENSURES(cerastes_owns_range(d, n) && cerastes_reads_range(s, n))
{
  std::memcpy(d, s, n);
}
