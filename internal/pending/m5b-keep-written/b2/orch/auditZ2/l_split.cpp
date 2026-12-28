#include <cerastes.h>
#include <type_traits>
int g(int k) CERASTES_ENSURES(r, r == 1) { return 1; }
int g(long k) CERASTES_ENSURES(r, r == 2) { return 2; }
int hh(char* p);
char hh(bool p);
constexpr int a[1] = {2};
int main() CERASTES_ENSURES(r, r == 1)
{
    return g((std::conditional_t<a[0] < typename std::make_signed<int>::type(sizeof(hh("ab"))), int, long>{}));
}
