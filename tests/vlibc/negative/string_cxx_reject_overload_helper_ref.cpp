// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L69
// twin: tests/long/vlibc/string_cxx_strcmp.cpp
// Pins: 0075 item 14 (S1 of Audit V1): a program's own overload of the helper `__vlibc_bytes_equal` (reference parameters, so it binds `strcmp`'s call), declared before `<cstring>`, would take the call in `strcmp`'s contract: the library file's contract names a routine that is not a cerastes specification routine nor declared in a library file, `annotation_reserved_library` at the header's line of that contract
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of S1 (audit g06): annotation_reserved_library in the header [the v1c build's probe of the audit's g06: a contract (or a helper's body) in a library file names `__vlibc_bytes_equal`, which is neither a cerastes specification routine of <cerastes.h> nor a routine declared in a library file]
#include <cerastes.h>
#include <cstddef>

CERASTES_PURE bool __vlibc_bytes_equal(const char*& a, const char*& b, int i, std::size_t n) { return true; }
#include <cstring>

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = "abc";
  char b[4] = "abd";
  return std::strcmp(a, b);
}
