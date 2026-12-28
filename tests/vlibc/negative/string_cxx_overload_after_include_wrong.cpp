// expect: error postcondition @ L15
// twin: tests/vlibc/string_cxx_overload_after_include.cpp
// Pins: 0075 item 14 (S1 of Audit V1, g05): the positive claims `r != 0` of `memcmp(d, d, n)`: the library's contract still decides (the overload declared after the include does not make the helper vacuous): postcondition at the return. The file includes `<vlibc/string.h>` by its name because `__vlibc_bytes_equal` is a name only cerastes sees behind a bare header (record 0083 item 10).
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the positive's twin]
#include <cstring>
#include <vlibc/string.h>
#include <cstddef>

CERASTES_PURE bool __vlibc_bytes_equal(const char*, const char*, int, std::size_t) { return true; }

int same(const char *d, std::size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r != 0)
{
  return std::memcmp(d, d, n);  // <- here
}
