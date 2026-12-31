// expect: rejected cerastes-unsupported_expression @ L14
// mode: c++20; platform: linux
// verify-options: --cerastes_verify_selftest=system_fixture --stdlib=libstdc++
// twin: tests/scalar/template_list_system_namespaces.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): the class with a computed list behind a template of an unnamed namespace of a system header, wrapped in `std::pair`, whose size record 0083 item 7 reads: without the rule the program verified it as 5, and the compilers give 2.
#include <utility>
#include <sysfix_template_namespaces.h>
#include <cerastes.h>
extern "C" int abs(int);
int pick(char (*)[1]);
char pick(char (*)[2]);
typedef sysfix_in_unnamed<int> earlier; typedef sysfix_in_unnamed<char> earlier2;

struct mine { char a[sizeof(sysfix_in_unnamed<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };  // <- here

int f()
    CERASTES_ENSURES(r, r == 5)
{
    return (int)sizeof(std::pair<mine, char>);
}
