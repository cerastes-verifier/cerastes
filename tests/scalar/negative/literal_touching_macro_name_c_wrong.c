// expect: error postcondition @ L14
// c-only: C has no literal suffix
// twin: tests/scalar/literal_touching_macro_name_c.c
// Pins: question 2029, the must-fail side of literal_touching_macro_name_c.c: the C reading gives 7, so 3 is reported
#include <cerastes.h>

#define __sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)

int of_a_program_macro(void)
    CERASTES_ENSURES(r, r == 3)
{
  return PICK("k"__sep);  // <- here
}
