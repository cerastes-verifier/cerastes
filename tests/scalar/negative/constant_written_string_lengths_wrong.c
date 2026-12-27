// expect: error postcondition @ L35
// expect: error postcondition @ L49
// expect: error postcondition @ L56
// expect: error postcondition @ L63
// mode: c23, c++20
// twin: tests/scalar/constant_written_string_lengths.c
// Pins: record 0084 C3 (ii), question 2025: each marked claim is one more than the length (the handed-on argument, `#__VA_ARGS__` alone and handed on, and with a
// macro of `<cerastes.h>` inside): the length is read, not left free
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
    CERASTES_ENSURES(r, r == 5)
{
  [[maybe_unused]] char a[sizeof(XS(abc))];
  return (int)sizeof a;  // <- here
}

int of_a_spaced_argument(void)
    CERASTES_ENSURES(r, r == 4)
{
  [[maybe_unused]] char a[sizeof(XS(a    b))];
  return (int)sizeof a;
}

int of_a_variadic_string(void)
    CERASTES_ENSURES(r, r == 6)
{
  [[maybe_unused]] char a[sizeof(STR(a, b))];
  return (int)sizeof a;  // <- here
}

int of_a_variadic_chain(void)
    CERASTES_ENSURES(r, r == 8)
{
  [[maybe_unused]] char a[sizeof(XSTR(abc, d))];
  return (int)sizeof a;  // <- here
}

int of_a_macro_of_cerastes(void)
    CERASTES_ENSURES(r, r == 40)
{
  [[maybe_unused]] char a[sizeof(XSTR(cerastes_old(a)))];
  return (int)sizeof a;  // <- here
}
