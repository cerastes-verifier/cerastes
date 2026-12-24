#include <cerastes.h>
namespace std
{
int terminate(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
}
int main()
{
  int v = std::terminate(3);
  CERASTES_CHECK(v == 3);
  return v == 3 ? 0 : 1;
}
