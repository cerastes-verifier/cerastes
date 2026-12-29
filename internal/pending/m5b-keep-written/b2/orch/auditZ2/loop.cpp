#include <cerastes.h>
#include <string>
#include <type_traits>
int id(int x) CERASTES_ENSURES(r, r == x) { return x; }
int main() CERASTES_ENSURES(r, r == 0)
{
    int n = 0;
    int m = -1;
    if (id(n) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/}) n = 7;
    return n;
}
