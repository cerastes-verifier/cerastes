// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L66
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L72
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L95
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L124
// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L130
// twin: tests/vlibc/string_cxx_strlen.cpp
// Pins: 0075 item 14 (S1 of Audit V1): a program's own `cerastes_strlen(const char*)` that returns 0, declared before `<cstring>`, would be the one `strlen`'s, `strcpy`'s, `vlibc_strcpy`'s, `strncpy`'s and `vlibc_strncpy`'s contracts name: refused at each of the five contracts of the header that are encoded whether or not they are called (L124 and L130 added with vlibc's `strncpy`, question 1029) (`annotation_reserved_library`)
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of S1 (audit g08): annotation_reserved_library in the header [the v1c build's probe of the audit's g08: a contract (or a helper's body) in a library file names `cerastes_strlen`, which is neither a cerastes specification routine of <cerastes.h> nor a routine declared in a library file]
#include <cerastes.h>
#include <cstddef>

CERASTES_PURE std::size_t cerastes_strlen(const char* s) { return 0; }
#include <cstring>

std::size_t f()
    CERASTES_ENSURES(r, r == 0)
{
  char a[4] = "abc";
  return std::strlen(a);
}
