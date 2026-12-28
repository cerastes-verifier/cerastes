// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L36
// expect: rejected cerastes-unsupported_expression @ L48
// twin: tests/memory/null_path_written_list.cpp
// verify-options: --stdlib=libc++
// Pins: question 2033: a value folded from a `const` array through an index that is an enumerator of a library header.
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is the value that the front end's library gives (1), so only
// the refusal fails the test. Tied to libc++ (record 0083 item 9): `std::regex_constants::error_collate`, the value it claims, is 1 under libc++ and 0 under libstdc++.
#include <cerastes.h>
#include <regex>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::regex_constants::error_collate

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
