#include <cerastes.h>
#include <string>
#include <type_traits>
int id(int x) CERASTES_ENSURES(r, r == x) { return x; }
int main() CERASTES_ENSURES(r, r == 1)
{
    int m = 0;
    int x = 1;
    int v[2] = {1, 1};
    return id(x) < 5 && m > ::std::conditional_t<(sizeof(std::string) == 24), int, unsigned>{/**/} - 1 ? 1 : 2;
}
