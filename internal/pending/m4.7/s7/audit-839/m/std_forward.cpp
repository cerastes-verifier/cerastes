#include <cerastes.h>
namespace std
{
int* forward(int* p)
    CERASTES_ENSURES(r, r == nullptr)
{
  return nullptr;
}
}
int main()
{
  int a = 1;
  int* q = std::forward(&a);
  CERASTES_CHECK(q == nullptr);
  return q == nullptr ? 0 : 1;
}
