#include <cerastes.h>
namespace std
{
int* move_if_noexcept(int* p)
    CERASTES_ENSURES(r, r == nullptr)
{
  return nullptr;
}
}
int main()
{
  int a = 1;
  int* q = std::move_if_noexcept(&a);
  CERASTES_CHECK(q == nullptr);
  return q == nullptr ? 0 : 1;
}
