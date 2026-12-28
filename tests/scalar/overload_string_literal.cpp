// expect: verified
// expect: native-ok
// Pins: question 2038 (B), record 0084 C8, the accepted side: a string literal where no overload has a pointer to a non-`const` character type (over `const char *` and `int`, or `bool`), a braced list and a literal where the name has one declaration, and a
// temporary with its type written as an argument of an overloaded name. The twin: negative/overload_string_literal_wrong.cpp
#include <cerastes.h>

int s(const char*) CERASTES_ENSURES(r, r == 1) { return 1; }
int s(int) CERASTES_ENSURES(r, r == 4) { return 4; }
int b(const char*) CERASTES_ENSURES(r, r == 2) { return 2; }
int b(bool) CERASTES_ENSURES(r, r == 3) { return 3; }
int only(const char*) CERASTES_ENSURES(r, r == 7) { return 7; }
struct Single { int v; };
int single(Single s) CERASTES_REQUIRES(s.v == 1) CERASTES_ENSURES(r, r == 1) { return s.v; }

struct Pair { int x; int y; };
int one(Pair p) CERASTES_REQUIRES(p.x == 1 && p.y == 2) CERASTES_ENSURES(r, r == 3) { return p.x + p.y; }
int q(Pair) CERASTES_ENSURES(r, r == 5) { return 5; }
int q(int) CERASTES_ENSURES(r, r == 6) { return 6; }

int of_a_literal()
    CERASTES_ENSURES(r, r == 1)
{
  return s("ab");
}

int of_an_element_address()
    CERASTES_ENSURES(r, r == 1)
{
  return s(&"ab"[1]);
}

int of_const_char_beside_bool()
    CERASTES_ENSURES(r, r == 2)
{
  return b("ab");
}

int of_one_declaration()
    CERASTES_ENSURES(r, r == 7)
{
  return only("ab");
}

int of_a_braced_list_to_one_declaration()
    CERASTES_ENSURES(r, r == 3)
{
  return one({1, 2});
}

int of_a_braced_list_of_one_to_one_declaration()
    CERASTES_ENSURES(r, r == 1)
{
  return single({1});
}

int of_a_temporary()
    CERASTES_ENSURES(r, r == 5)
{
  return q(Pair{1, 2});
}
