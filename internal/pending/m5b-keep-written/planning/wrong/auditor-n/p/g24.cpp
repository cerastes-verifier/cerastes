#include <string_view>
#include <cerastes.h>
#define CMP ((int)std::string_view("c").compare("a"))
#define DIFF ((int)std::string_view("c").compare("a") + (int)std::string_view("abc").find('c') * 0)
#define Z (DIFF - 2)
#define MIX (0 * (int)sizeof(std::string_view("").find('a')))
#define SZ ((int)sizeof(char[DIFF]) + MIX)
#define NX ((int)noexcept(std::string_view("").find('a')) + MIX)
enum E { A, B, C };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  constexpr E e = (E)SZ; switch (e) { case A: return 5; case B: return 6; case C: return 2; } return 9;
}
int main() { return f(1); }
