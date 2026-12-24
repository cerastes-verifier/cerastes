#include <cerastes.h>
namespace std
{
int* as_const(int* p)
    CERASTES_ENSURES(r, r == nullptr)
{
  return nullptr;
}
}
int main()
{
  int a = 1;
  int* q = std::as_const(&a);
  CERASTES_CHECK(q == nullptr);
  return q == nullptr ? 0 : 1;
}
