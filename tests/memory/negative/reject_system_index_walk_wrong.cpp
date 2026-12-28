// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L39
// expect: rejected cerastes-unsupported_expression @ L51
// expect: rejected cerastes-unsupported_expression @ L63
// expect: rejected cerastes-unsupported_expression @ L72
// expect: rejected cerastes-unsupported_expression @ L76
// twin: tests/memory/null_path_written_list.cpp
// verify-options: --stdlib=libc++
// Pins: question 2033: the walk into a `const` object's own list: a null read and a copy through an index that is an enumerator of a library header.
// A system file's enumerator is refused as a value (record 0018) and so as an index. Each claim is the value that the front end's library gives (1), so only
// the refusal fails the test. Tied to libc++ (record 0083 item 9): `std::regex_constants::error_collate`, the value it claims, is 1 under libc++ and 0 under libstdc++.
#include <cerastes.h>
#include <regex>
// 1 in libc++, which cerastes reads; 0 in libstdc++, which the compilers' binaries here link
#define EC std::regex_constants::error_collate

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
