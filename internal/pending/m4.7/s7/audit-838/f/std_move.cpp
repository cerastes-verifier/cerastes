#include <cerastes.h>
namespace std
{
int move(int x)
    CERASTES_ENSURES(r, r == 5)
{
  (void)x;
  return 5;
}
int abs(int x)
    CERASTES_ENSURES(r, r == 5)
{
  (void)x;
  return 5;
}
}
int main()
{
  int v = std::move(3) + std::abs(-3);
  CERASTES_CHECK(v == 10);
  return v == 10 ? 0 : 1;
}
