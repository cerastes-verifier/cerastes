// Audit S: all compilers give 6 (alignment 1); the front end gives 12 (alignment 4).
#include <cerastes.h>
#include <tuple>
#pragma pack(push, 1)
struct Packed { char c; alignas(4) int i; char d; };
#pragma pack(pop)

int size_of_it()
    CERASTES_ENSURES(r, r == 12)
{
  return (int)sizeof(std::tuple<Packed>);
}

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(std::tuple<Packed>)] = {};
  a[11] = 7;
  return a[11];
}

int main()
{
  return size_of_it() == 12 ? 0 : 1;
}
