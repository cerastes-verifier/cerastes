// expect: rejected cerastes-verifier_header_name @ L10
// mode: c++20
// twin: tests/vlibc/string_cxx_overload_after_include.cpp
// Pins: record 0083 item 10 (questions 2127, 2145, 2151): `__vlibc_bytes_equal` is a helper of vlibc's `<string.h>` that only cerastes sees behind a bare `<cstring>`; a program that declares a function of that name there is refused at the declaration.
// Pre-registered from question 2151 (the owner's (a)), record 0083 item 10 and record 0011's amendment of 2026-12-28, before edg-backend-B's rules stood.
#include <cstring>
#include <cerastes.h>
#include <cstddef>

CERASTES_PURE bool __vlibc_bytes_equal(const char*, const char*, int, std::size_t) { return true; }  // <- here

int same(const char *d, std::size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(d, n))
    CERASTES_ENSURES(r, cerastes_reads_range(d, n) && r == 0)
{
  return std::memcmp(d, d, n);
}
