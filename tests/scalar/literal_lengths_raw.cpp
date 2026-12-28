// expect: verified
// expect: native-ok
// Pins: record 0084, half B session b2 part 3 (a): the length of a raw literal, with a prefix and without, is accepted in an array's size with the count of g++ 16, clang 21 and the front end. The twin:
// negative/literal_lengths_raw_wrong.cpp. The functions that hold the literals stand in headers/literal_lengths_raw.h: scripts/mutate.py lexes no raw string literal
#include <cerastes.h>
#include "headers/literal_lengths_raw.h"

int main()
    CERASTES_ENSURES(r, r == 0)
{
  return of_a_raw_literal() + of_a_delimited_raw_literal() + of_a_prefixed_raw_literal() - 20;
}
