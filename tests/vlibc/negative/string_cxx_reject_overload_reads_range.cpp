// expect: rejected cerastes-annotation_reserved_library @ third_party/vlibc/include/vlibc/string.h:L44
// twin: tests/vlibc/string_cxx_memcmp.cpp
// Pins: 0075 item 14 (S1 of Audit V1): a program's own `cerastes_reads_range(const char*, std::size_t)` that is always true, declared before `<cstring>`, would be the one the helper `__vlibc_bytes_equal`'s own `requires` names (the helper's body would then verify against a vacuous precondition: audit g13 was stopped only by Silicon): refused at the helper's declaration
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: Pre-registered for the fix of S1 (audit g13): annotation_reserved_library in the header [the v1c build's probe of the audit's g13: a contract (or a helper's body) in a library file names `cerastes_reads_range`, which is neither a cerastes specification routine of <cerastes.h> nor a routine declared in a library file]
#include <cerastes.h>
#include <cstddef>

CERASTES_PURE bool cerastes_reads_range(const char* p, std::size_t n) { return true; }
#include <cstring>

int f()
{
  return 0;
}
