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
#define DZ ((SZ - 2) + MIX)
#define NZ (int)noexcept(std::string_view("").find('a'))
struct P { long a; long b; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr P a[2] = {{DZ, 1}, {}}; P r = a[0]; return (int)r.a;
}
int main() { return f(1); }
