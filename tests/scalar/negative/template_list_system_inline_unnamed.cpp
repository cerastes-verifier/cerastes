// expect: rejected cerastes-unsupported_expression @ L13
// mode: c++20; platform: linux
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/template_list_system_namespaces.cpp
// Pins: record 0084 C9 (i) (unsound, older, in `main`): a class template that a system header declares in an unnamed namespace inside an inline one at file scope is found unqualified, so the lists behind its name are judged. The front end reads `noexcept(abs(0))` as false and g++ and clang++ as true: without the rule the program verified `sizeof` as 4, and the compilers give 1.
#include <sysfix_template_namespaces.h>
#include <cerastes.h>
extern "C" int abs(int);
int pick(char (*)[1]);
char pick(char (*)[2]);
typedef sysfix_in_both<int> earlier; typedef sysfix_in_both<char> earlier2;

struct mine { char a[sizeof(sysfix_in_both<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };  // <- here

int f()
    CERASTES_ENSURES(r, r == 4)
{
    return (int)sizeof(mine);
}
