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
#define C(x) x
#define A(x) C(x)
#define B(y) A(y) + (SZ - 2) + MIX * A(y)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  constexpr int x = B(1); return x;
}
int main() { return f(1); }
