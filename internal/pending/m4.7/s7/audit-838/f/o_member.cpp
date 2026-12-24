#include <cerastes.h>
#include <cstring>
struct S
{
  int strlen;
  int puts(int x) const
      CERASTES_ENSURES(r, r == x)
  {
    return x;
  }
  static int memmove(int x)
      CERASTES_ENSURES(r, r == x)
  {
    return x;
  }
};
namespace n
{
int memmove(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int bcmp = 3;
}
int main()
{
  S s{1};
  int v = s.puts(2) + S::memmove(3) + n::memmove(4) + s.strlen;
  CERASTES_CHECK(v == 10);
  return v == 10 ? 0 : 1;
}
