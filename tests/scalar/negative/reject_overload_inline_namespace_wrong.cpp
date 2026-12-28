// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: frontend-warning deprecated_string_conv @ L27
// expect: frontend-warning nonstd_braces @ L29
// mode: c++20
// twin: tests/scalar/overload_reach_of_one_function.cpp
// Pins: record 0084 C8, question 2038 (B): a `using` directive that names an inline namespace brings what stands in the namespace around it, so the call reaches a second declaration. A string literal, a zero that is not written `0`, and a braced list; each
// function claims the front end's choice (the global function), g++ and clang++ choose the other one, so only the refusal fails the test
#include <cerastes.h>

struct P { int i; char c; };
struct PP { P p; int k; };
struct PD { int x; int y; };

namespace Strings { inline namespace v1 { int s(bool) CERASTES_ENSURES(r, r == 4) { return 4; } } }
namespace Zeros { inline namespace v1 { int z(unsigned short, long) CERASTES_ENSURES(r, r == 2) { return 2; } } }
namespace Lists { inline namespace v1 { int b(PD, int) CERASTES_ENSURES(r, r == 4) { return 4; } } }
using namespace Strings::v1;
using namespace Zeros::v1;
using namespace Lists::v1;

int s(char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int z(int*, int) CERASTES_ENSURES(r, r == 1) { return 1; }
int b(PP, long) CERASTES_ENSURES(r, r == 1) { return 1; }

int of_a_string_literal() CERASTES_ENSURES(r, r == 1) { return s("ab"); }  // <- 1
int of_a_zero() CERASTES_ENSURES(r, r == 1) { return z(int{}, 1); }  // <- 2
int of_a_braced_list() CERASTES_ENSURES(r, r == 1) { return b({{{1}}}, 1); }  // <- 3
