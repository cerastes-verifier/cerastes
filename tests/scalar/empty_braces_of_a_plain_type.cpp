// expect: verified
// expect: native-ok
// Pins: record 0084 C7 (v), the accepted side: a value made by empty braces where the text shows a fundamental type's own words, the name of the enumeration, a plain alias or typedef of a verified file (through other such names, to a pointer too), no type at
// all, or `T()`. The twin: negative/empty_braces_of_a_plain_type_wrong.cpp
#include <cerastes.h>

enum Mode { OFF, ON };
using Count = int;
typedef Count Total;
typedef const int* Where;

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(long) CERASTES_ENSURES(r, r == 2) { return 2; }

int of_a_fundamental_type()
    CERASTES_ENSURES(r, r == 1)
{
  return pick(int{}) + int{} + static_cast<int>(bool{}) + static_cast<int>(unsigned{});
}

int of_an_enumeration()
    CERASTES_ENSURES(r, r == 0)
{
  return Mode{} == OFF ? 0 : 1;
}

int of_a_plain_alias()
    CERASTES_ENSURES(r, r == 1)
{
  return pick(Count{});
}

int of_a_typedef_of_an_alias()
    CERASTES_ENSURES(r, r == 0)
{
  return Total{} + 0;
}

bool of_a_pointer_typedef()
    CERASTES_ENSURES(r, r)
{
  return Where{} == nullptr;
}

int of_no_type()
    CERASTES_ENSURES(r, r == 0)
{
  Count c = {};
  return c;
}

int of_parentheses()
    CERASTES_ENSURES(r, r == 4)
{
  return static_cast<int>(sizeof((Count())));
}
