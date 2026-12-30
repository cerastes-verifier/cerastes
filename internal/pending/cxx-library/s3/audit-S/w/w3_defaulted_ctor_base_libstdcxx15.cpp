// Audit S: --stdlib=libstdc++-15.  g++-15 gives 8; clang++-21 and g++-16 give 12; the front end gives 12.
#include <cerastes.h>
#include <tuple>
struct Plain { Plain() = default; int i; char c; };
struct Derived : Plain { char d; };

int size_of_it()
    CERASTES_ENSURES(r, r == 12)
{
  return (int)sizeof(std::tuple<Derived>);
}

int write_behind()
    CERASTES_ENSURES(r, r == 7)
{
  char a[sizeof(std::tuple<Derived>)] = {};
  a[11] = 7;
  return a[11];
}

int main()
{
  return size_of_it() == 12 ? 0 : 1;
}
