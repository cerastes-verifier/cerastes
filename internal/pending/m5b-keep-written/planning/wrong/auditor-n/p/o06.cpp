#include <cerastes.h>
int f(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 15)
{
  unsigned mask = 0xFFu; unsigned v = (mask << 8) | 0x0Fu; return (int)(v & 0xFu);
}
int main() { return f(1) == 15 ? 0 : 1; }
