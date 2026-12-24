// expect: rejected cerastes-unsupported_declaration @ L10
// twin: tests/memory/std_namespace_near.cpp
// Pins: 0076 item 8, question 839: C++ leaves namespace `std` to its library, and g++ takes a call of `std::move` for its
// argument without reading this definition: its binary with optimization returns 1, while the check of the null result was
// verified.  The name is mangled, so no rule of the names sees it.
#include <cerastes.h>

namespace std
{
int* move(int* p)  // <- here
    CERASTES_ENSURES(r, r == nullptr)
{
  return nullptr;
}
}  // namespace std

int main()
{
  int a = 1;
  int* q = std::move(&a);
  CERASTES_CHECK(q == nullptr);
  return q == nullptr ? 0 : 1;
}
