#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr int x = false; constexpr int y = 'a'; constexpr long z = 5; constexpr unsigned w = 5; constexpr short s = 7; constexpr char c = 65; return x + y + (int)z + w + s + c;
}
int main() { return f(1); }
