// Audit S: g++-16 and clang++-21 give 12; the front end gives 8 (as g++-15 and -fabi-version=20 do).
#include <cerastes.h>
#include <tuple>
struct NoCopy { NoCopy(const NoCopy&) = delete; int i; char c; };
struct Derived : NoCopy { char d; };

int size_of_it()
    CERASTES_ENSURES(r, r == 8)
{
  return (int)sizeof(std::tuple<Derived>);
}

int main()
{
  return size_of_it() == 8 ? 0 : 1;
}
