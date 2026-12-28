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
struct P { long a; long b; }; int g(P p) { return (int)p.a; }
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  return g(P{DZ, {}});
}
int main() { return f(1); }
