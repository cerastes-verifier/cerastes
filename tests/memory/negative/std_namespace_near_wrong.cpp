// expect: error check @ L19
// twin: tests/memory/std_namespace_near.cpp
// Pins: 0076 item 8, question 839: the twin of std_namespace_near.cpp: the program's own `std` namespace is still verified.
#include <cerastes.h>

namespace mine::std
{
int* move(int*)
    CERASTES_ENSURES(r, r == nullptr)
{
  return nullptr;
}
}  // namespace mine::std

int main()
{
  int a = 1;
  int* q = mine::std::move(&a);
  CERASTES_CHECK(q != nullptr);  // <- here
  return q == nullptr ? 0 : 1;
}
