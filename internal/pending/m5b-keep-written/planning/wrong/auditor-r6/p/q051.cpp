#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  constexpr char32_t x = U'\u00e9'; constexpr char16_t y = u'\u00e9'; constexpr wchar_t z = L'a'; constexpr char8_t w = u8'a'; return (int)x + (int)y + z + w;
}
int main() { return f(1); }
