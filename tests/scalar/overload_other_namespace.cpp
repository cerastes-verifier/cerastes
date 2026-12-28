// expect: verified
// expect: native-ok
// Pins: record 0084 C8, the accepted side of the ways to a second declaration: a function of the same name in a namespace that the call does not reach (no `using` of it, no argument of it, no namespace around the call) is not another candidate, so a zero
// that compilers read differently is accepted: there is one function it can mean. The twin: negative/overload_other_namespace_wrong.cpp
#include <cerastes.h>

namespace Far { int k(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int k(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }

namespace Other { int unrelated(int v) CERASTES_ENSURES(r, r == v) { return v; } }
using namespace Other;
using Other::unrelated;

int of_a_namespace_that_is_not_reached()
    CERASTES_ENSURES(r, r == 4)
{
  return k((long)0);
}

int of_the_other_name()
    CERASTES_ENSURES(r, r == 7)
{
  return unrelated(7);
}
