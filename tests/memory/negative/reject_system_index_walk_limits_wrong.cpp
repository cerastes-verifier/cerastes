// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L63
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_expression @ L76
// twin: tests/memory/null_path_written_list.cpp
// Not tied: the value it claims is 1 under libstdc++ and under libc++.
// Pins: question 2033: reject_system_index_walk_wrong.cpp with another enumerator of a library header, `std::round_to_nearest` of `<limits>` (1 in both libraries), so that the rule is pinned on the default library too.
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is 1, the value in both libraries,
// so only the refusal fails the test.
#include <cerastes.h>
#include <limits>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::round_to_nearest

static int g = 0;
struct P { int* a; int* b; int n; };

// a2: an element of a pointer table
namespace element
{
constexpr int* q[3] = {&g, nullptr, &g};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = q[EC];  // <- here
  return p == nullptr;
}
}

// k01: a member of an element
namespace member_of_element
{
constexpr P T[3] = {{&g, &g, 0}, {&g, nullptr, 1}, {&g, &g, 2}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = T[EC].b;  // <- here
  return p == nullptr;
}
}

// k12: compared where it stands
namespace compared
{
constexpr int* q[3] = {&g, nullptr, &g};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  return q[EC] == nullptr;  // <- here
}
}

// o07: an element of a member array
namespace member_array
{
struct B { int* a[3]; };
constexpr B b = {{&g, nullptr, &g}};
int f()
    CERASTES_ENSURES(r, r == 1)
{
  int* p = b.a[EC];  // <- here
  return p == nullptr;
}
}

// k03: a copy of an element of a member array
namespace copied
{
struct B { P it[3]; };
constexpr B b = {{{&g, &g, 0}, {&g, nullptr, 1}, {&g, &g, 2}}};  // <- here
int f()
    CERASTES_ENSURES(r, r == 1)
{
  P t = b.it[EC];  // <- here
  return t.n;
}
}
