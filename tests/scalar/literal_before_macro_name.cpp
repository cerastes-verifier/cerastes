// expect: verified
// expect: native-ok
// Pins: question 2029: a space between a literal and a macro's name ends the literal for all three, so those programs stay accepted, their values those of g++ 16 and clang 21; so do a name that begins with one `_` behind a literal (all three read a suffix) and the digit separators of a skipped group. The literal that a line splice ends stands in headers/literal_before_macro_name_splice.h: scripts/mutate.py lexes no splice outside a directive. The twin claims other values
#include <cerastes.h>
#include "headers/literal_before_macro_name_splice.h"

#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define __sep , 7,
#define _sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)
#define NEVER_USED "k"_sep
#define NEVER_USED_EITHER "k"_

#if 0
x = 0x1'ff'ff;
#endif

int of_a_program_macro()
    CERASTES_ENSURES(r, r == 7)
{
  return PICK("k" __sep);
}

int of_a_name_with_one_underscore()
    CERASTES_ENSURES(r, r == 3)
{
  return PICK("k"_sep);
}

#define JOINED PICK("k" __sep)

int of_a_replacement_text()
    CERASTES_ENSURES(r, r == 7)
{
  return JOINED;
}

int of_an_empty_macro()
    CERASTES_ENSURES(r, r == 3)
{
  [[maybe_unused]] char b[sizeof("ab" EMPTY)];
  return static_cast<int>(sizeof b);
}

int of_a_character_literal()
    CERASTES_ENSURES(r, r == 99)
{
  return 'c' EMPTY;
}
