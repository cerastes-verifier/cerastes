// expect: verified
// expect: native-ok
// Pins: 0075 item 14 (S1 of Audit V1, g05): a program's own overload of the helper `__vlibc_bytes_equal` (an `int` index, so a different function) declared AFTER `<cstring>` is not what `memcmp`'s contract named: the program is accepted and `memcmp(d, d, n) == 0` is still proved from the library's helper. The file includes `<vlibc/string.h>` by its name because `__vlibc_bytes_equal` is a name only cerastes sees behind a bare header (record 0083 item 10).
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: verifies [the audit's probe g05 is accepted on the v1c build (no-Silicon probe); the verdict of this file is registered from the audit's a10 (memcmp of one range with itself, verified there)]
#include <cstring>
#include <vlibc/string.h>
#include <cstddef>

CERASTES_PURE bool __vlibc_bytes_equal(const char*, const char*, int, std::size_t) { return true; }

int same(const char *d, std::size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0)
{
  return std::memcmp(d, d, n);
}
