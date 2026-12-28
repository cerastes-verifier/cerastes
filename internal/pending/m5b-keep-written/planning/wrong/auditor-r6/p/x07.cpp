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
#define MM(c) ((-2147483647 - c ## L * 0 - 1) % -1)
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 0)
{
  const long x = MM(1); return x;
}
int main() { return f(1); }
