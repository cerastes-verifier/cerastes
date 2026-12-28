// expect: error postcondition @ L16
// expect: error postcondition @ L17
// expect: error postcondition @ L18
// mode: c++20
// twin: tests/scalar/overload_reach_of_one_function.cpp
// Pins: record 0084 C8, the must-fail side of overload_reach_of_one_function.cpp: the accepted calls take the value of the function that they mean, so a claim of the other overload's value is reported and nothing is refused
#include <cerastes.h>

namespace Far { int k(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int k(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }
namespace Strings { inline namespace v1 { int s(bool) CERASTES_ENSURES(r, r == 4) { return 4; } } }
using namespace Strings::v1;
int s(const char*) CERASTES_ENSURES(r, r == 1) { return 1; }
namespace First { extern "C" int c(const char*) CERASTES_ENSURES(r, r == 1) { return 1; } }

int of_a_zero() CERASTES_ENSURES(r, r == 1) { return k((long)0); }  // <- 1
int of_an_inline_namespace() CERASTES_ENSURES(r, r == 4) { return s("ab"); }  // <- 2
namespace Second { extern "C" int c(const char*); int c(bool) CERASTES_ENSURES(r, r == 4) { return 4; } int of_c_linkage() CERASTES_ENSURES(r, r == 4) { return c("ab"); } }  // <- 3
