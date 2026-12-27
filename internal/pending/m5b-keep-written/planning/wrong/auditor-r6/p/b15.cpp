#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]))
#define ONE 1
#define ZERO 0
#define ZI int()
#define ZB int{}
#define CH 'a'
#define T1 true
#define N2 noexcept(std::string_view("").find('a'))
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr bool x = T1 != N2 && T1; return x;
}
int main() { return f(1); }
