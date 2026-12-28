// expect: rejected cerastes-verifier_header_name @ L11
// mode: c++20
// twin: tests/vlibc/header_name_build_linkage_brackets.cpp
// Pins: record 0083 item 10 (4), Place: `<vlibc/stdlib.h>` inside a namespace of the program, behind a bare <stdlib.h>: the build declares `M::labs(long)` there and cerastes read the header at global scope before.  `labs` is the platform's name.  Native binary (clang++-21, g++-16 and g++): `M::t()` returns 1; the claim is 7.
// Written from the text of record 0083 item 10, "Another compiler's build, compared" (question 2156).
#include <cerastes.h>
#include <stdlib.h>

namespace M
{
#include <vlibc/stdlib.h>
int labs(short) CERASTES_ENSURES(r, r == 7)
{
  return 7;
}
int t() CERASTES_ENSURES(r, r == 7)
{
  return static_cast<int>(labs(1L));
}
}

int main()
{
  return M::t();
}
