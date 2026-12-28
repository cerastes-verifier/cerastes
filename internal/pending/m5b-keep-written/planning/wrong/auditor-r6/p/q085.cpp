#include <cerastes.h>

int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, true)
{
  const char8_t* s = u8"abc"; const wchar_t* w = L"abc"; return s[0] + w[0];
}
int main() { return f(1); }
