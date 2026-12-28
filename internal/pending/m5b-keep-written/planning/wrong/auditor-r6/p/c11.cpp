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
struct P { int a; int b; }; struct Q { P p; long z; };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  constexpr Q q = {{}, DZ}; Q r = q; return (int)r.z;
}
int main() { return f(1); }
