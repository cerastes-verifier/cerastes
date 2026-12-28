// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_expression @ L29
// expect: rejected cerastes-unsupported_expression @ L34
// mode: c++20
// twin: tests/scalar/overload_other_namespace.cpp
// Pins: record 0084 C8, question 2038 (B): each of the ways in which a call reaches a second declaration of its name in another namespace: a `using` declaration, a `using` directive, argument-dependent lookup, and a namespace around the call where the
// callee is found through its argument. Each call has a zero that is not every compiler's null pointer, and each claim is the front end's own, so only the refusal fails the test
#include <cerastes.h>

namespace Declared { int k(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int k(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }
using Declared::k;

namespace Opened { int j(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int j(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }
using namespace Opened;

namespace Tags
{
struct Tag { int v; };
int h(Tag, int*) CERASTES_ENSURES(r, r == 1) { return 1; }
int m(Tag, unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }
}
int h(Tags::Tag, unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }

int of_a_using_declaration() CERASTES_ENSURES(r, r == 4) { return k((long)0); }  // <- 1
int of_a_using_directive() CERASTES_ENSURES(r, r == 4) { return j((long)0); }  // <- 2
int of_a_namespace_of_an_argument() CERASTES_ENSURES(r, r == 4) { Tags::Tag t{0}; return h(t, (long)0); }  // <- 3

namespace Around
{
int m(Tags::Tag, int*) CERASTES_ENSURES(r, r == 1) { return 1; }
int of_the_namespace_around_the_call() CERASTES_ENSURES(r, r == 4) { Tags::Tag t{0}; return m(t, (long)0); }  // <- 4
}
