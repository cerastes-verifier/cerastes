// expect: error postcondition @ L17
// expect: error postcondition @ L23
// twin: tests/scalar/literal_before_macro_name.cpp
// Pins: question 2029, the must-fail side of literal_before_macro_name.cpp: with a space the literal ends for all three, so the front end's reading of a claim that the literal and the name are one token is reported
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)
#define __sep , 7,
#define _sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)

int of_a_program_macro()
    CERASTES_ENSURES(r, r == 3)
{
  return PICK("k" __sep);  // <- here
}

int of_a_name_with_one_underscore()
    CERASTES_ENSURES(r, r == 7)
{
  return PICK("k"_sep);  // <- here
}
