// expect: verified
// expect: native-ok
// mode: c++20; platform: linux
// verify-options: --cerastes_verify_selftest=system_fixture
// Pins: record 0084 C9 (i): a class template that a system header declares in an unnamed or an inline namespace at file scope is found unqualified, so its list is judged, and a list of a type alone is accepted. The twins are negative/template_list_system_unnamed.cpp, _inline.cpp and _inline_unnamed.cpp (a computed list) and negative/template_list_system_namespaces_wrong.cpp (other values).
#include <sysfix_template_namespaces.h>
#include <cerastes.h>

struct of_unnamed { char a[sizeof(sysfix_in_unnamed<int>)]; };
struct of_inline { char a[sizeof(sysfix_in_inline<short>)]; };
struct of_both { char a[sizeof(sysfix_in_both<long>)]; };

int of_the_sizes()
    CERASTES_ENSURES(r, r == 824)
{
    return (int)sizeof(of_unnamed) + 10 * (int)sizeof(of_inline) + 100 * (int)sizeof(of_both);
}
