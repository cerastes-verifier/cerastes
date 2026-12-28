// expect: rejected cerastes-unsupported_expression @ L21
// twin: tests/memory/null_path_written_list.cpp
// Not tied: the value it claims is 1 under libstdc++ and under libc++.
// Pins: question 2033: reject_system_index_member_wrong.cpp with another enumerator of a library header, `std::round_to_nearest` of `<limits>` (1 in both libraries), so that the rule is pinned on the default library too.
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is 1, the value in both libraries,
// so only the refusal fails the test.
#include <cerastes.h>
#include <limits>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::round_to_nearest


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
