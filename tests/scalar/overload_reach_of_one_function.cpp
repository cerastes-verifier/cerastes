// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0084 C8, the accepted side of the three layouts: each of them where the second declaration is out of reach (a `using` directive for an inline namespace that has no function of the name, a function with C linkage and no second one, an argument
// that names a function with one declaration, or a function of another name with C linkage), and `s("ab")` over `const char *` and `bool`, which every compiler reads alike, in each layout. `main` runs each function to the value that its contract states.
// The twin: negative/overload_reach_of_one_function_wrong.cpp. The functions that are arguments alone stand in headers/overload_reach_arguments.h, since an empty body has nothing to mutate
#include <cerastes.h>
#include "headers/overload_reach_arguments.h"

struct P { int i; int j; };
struct PD { int x; int y; };

namespace Lib { inline namespace v1 { int unrelated(int v) CERASTES_ENSURES(r, r == v) { return v; } } }
using namespace Lib::v1;

namespace Far { int k(int*) CERASTES_ENSURES(r, r == 1) { return 1; } }
int k(unsigned short) CERASTES_ENSURES(r, r == 4) { return 4; }

namespace Strings { inline namespace v1 { int s(bool) CERASTES_ENSURES(r, r == 4) { return 4; } } }
using namespace Strings::v1;
int s(const char*) CERASTES_ENSURES(r, r == 1) { return 1; }

namespace First { extern "C" int c(const char*) CERASTES_ENSURES(r, r == 1) { return 1; } }
namespace Second
{
extern "C" int c(const char*);
extern "C" int only(P) CERASTES_ENSURES(r, r == 7) { return 7; }
int c(bool) CERASTES_ENSURES(r, r == 4) { return 4; }
int of_const_char_beside_c_linkage() CERASTES_ENSURES(r, r == 1) { return c("ab"); }
int of_one_c_function() CERASTES_ENSURES(r, r == 7) { return only({1, 2}); }
}

namespace Tags
{
struct Tag { int v; };
int f(void (*)(int), bool) CERASTES_ENSURES(r, r == 4) { return 4; }
int q(void (*)(int), PD) CERASTES_ENSURES(r, r == 4) { return 4; }
}

int f(void (*)(int), const char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int q(void (*)(int), PD) CERASTES_ENSURES(r, r == 1) { return 1; }

int of_the_other_name_of_a_directive()
    CERASTES_ENSURES(r, r == 7)
{
  return unrelated(7);
}

int of_a_zero_beside_a_directive_and_c_linkage()
    CERASTES_ENSURES(r, r == 4)
{
  return k((long)0);
}

int of_const_char_beside_an_inline_namespace()
    CERASTES_ENSURES(r, r == 1)
{
  return s("ab");
}

int of_const_char_beside_an_overloaded_argument()
    CERASTES_ENSURES(r, r == 1)
{
  return f(two_declarations, "ab");
}

int of_a_braced_list_beside_a_function_of_one_declaration()
    CERASTES_ENSURES(r, r == 1)
{
  return q(one_declaration, {1, 2});
}

int main()
    CERASTES_ENSURES(r, r == 0)
{
  if (of_the_other_name_of_a_directive() != 7 || of_a_zero_beside_a_directive_and_c_linkage() != 4 || of_const_char_beside_an_inline_namespace() != 1 || Second::of_const_char_beside_c_linkage() != 1 || Second::of_one_c_function() != 7 ||
      of_const_char_beside_an_overloaded_argument() != 1 || of_a_braced_list_beside_a_function_of_one_declaration() != 1)
  {
    return 1;
  }
  return 0;
}
