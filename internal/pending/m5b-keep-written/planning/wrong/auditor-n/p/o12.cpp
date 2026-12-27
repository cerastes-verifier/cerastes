#include <cerastes.h>
enum class Mode : int { Off = 0, On = 1 };
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  Mode m = Mode::On; return m == Mode::On ? static_cast<int>(m) : 0;
}
int main() { return f(1) == 1 ? 0 : 1; }
