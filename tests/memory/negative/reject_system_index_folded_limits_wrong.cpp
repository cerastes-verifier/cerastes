// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L48
// twin: tests/memory/null_path_written_list.cpp
// Not tied: the value it claims is 1 under libstdc++ and under libc++.
// Pins: question 2033: reject_system_index_folded_wrong.cpp with another enumerator of a library header, `std::round_to_nearest` of `<limits>` (1 in both libraries), so that the rule is pinned on the default library too.
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is 1, the value in both libraries,
// so only the refusal fails the test.
#include <cerastes.h>
#include <limits>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::round_to_nearest

static int g = 0;
struct P { int* a; int* b; int n; };

// k02: a member of an element, returned
namespace returned
{
constexpr P T[3] = {{&g, &g, 0}, {&g, nullptr, 1}, {&g, &g, 2}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  return T[EC].n;  // <- here
}
}

// o09: a named constant
namespace named
{
struct V { int n; int m; };
constexpr V T[3] = {{0, 0}, {1, 1}, {2, 2}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = T[EC].n;  // <- here
  return x;
}
}

// o13: an element of a matrix
namespace matrix
{
constexpr int m[2][3] = {{0, 1, 2}, {3, 4, 5}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = m[0][EC];  // <- here
  return x;
}
}
