// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0084 C3 (ii), question 2025: the length of a string that the program's own text makes is written, so it stays accepted: a literal, a parameter
// stringized with no macro in the argument, the same handed on through a second macro of the program, `#__VA_ARGS__` alone and handed on through `__VA_ARGS__`, and
// with a macro of `<cerastes.h>` inside (each claim is the value of gcc 16 and clang 21 too). The twin claims lengths wrong.
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)
#define LEN(x) sizeof(#x)
#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)

int of_a_literal(void)
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char a[sizeof("ab")];
  return (int)sizeof a;
}

int of_a_stringized_argument(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char a[LEN(abc)];
  return (int)sizeof a;
}

int of_a_handed_on_argument(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char a[sizeof(XS(abc))];
  return (int)sizeof a;
}

int of_a_spaced_argument(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char a[sizeof(XS(a    b))];
  return (int)sizeof a;
}

int of_a_variadic_string(void)
    CERASTES_ENSURES(r, r == 5)
{
  [[maybe_unused]] char a[sizeof(STR(a, b))];
  return (int)sizeof a;
}

int of_a_variadic_chain(void)
    CERASTES_ENSURES(r, r == 7)
{
  [[maybe_unused]] char a[sizeof(XSTR(abc, d))];
  return (int)sizeof a;
}

int of_a_macro_of_cerastes(void)
    CERASTES_ENSURES(r, r == 39)
{
  [[maybe_unused]] char a[sizeof(XSTR(cerastes_old(a)))];
  return (int)sizeof a;
}
