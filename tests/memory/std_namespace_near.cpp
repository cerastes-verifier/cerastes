// expect: verified
// expect: native-ok
// Pins: 0076 item 8, question 839: what stays accepted beside the refusal of a definition in namespace `std`: a namespace
// `std` inside one of the program's own, which is not the library's.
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
  CERASTES_CHECK(q == nullptr);
  return q == nullptr ? 0 : 1;
}
