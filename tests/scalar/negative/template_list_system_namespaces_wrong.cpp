// expect: error postcondition @ L16
// mode: c++20; platform: linux
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/template_list_system_namespaces.cpp
// Pins: record 0084 C9 (i): the sizes of the classes that the accepted lists build are those of the compilers, the template holding a `T`.
#include <sysfix_template_namespaces.h>
#include <cerastes.h>

struct of_unnamed { char a[sizeof(sysfix_in_unnamed<int>)]; };
struct of_inline { char a[sizeof(sysfix_in_inline<short>)]; };
struct of_both { char a[sizeof(sysfix_in_both<long>)]; };

int of_the_sizes()
    CERASTES_ENSURES(r, r == 111)
{
    return (int)sizeof(of_unnamed) + 10 * (int)sizeof(of_inline) + 100 * (int)sizeof(of_both);  // <- here
}
