// expect: rejected cerastes-unsupported_expression @ L21
// twin: tests/memory/null_path_written_list.cpp
// verify-options: --stdlib=libc++
// Pins: question 2033: a value folded from a member array of a `const` structure through an index that is an enumerator of a library header (older than the merge, in `main`).
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is the value that the front end's library gives (1), so only
// the refusal fails the test. Tied to libc++ (record 0083 item 9): `std::regex_constants::error_collate`, the value it claims, is 1 under libc++ and 0 under libstdc++.
#include <cerastes.h>
#include <regex>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::regex_constants::error_collate


// main1
namespace member_element
{
struct B { int a[3]; };
constexpr B b = {{7, 1, 7}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = b.a[EC];  // <- here
  return x;
}
}
