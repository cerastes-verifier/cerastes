// expect: verified
// expect: native-ok
// Pins: record 0084 C3 (ii), half B session b2 (question 2035 (3)): the length of a literal with a prefix and of a raw literal is accepted in an array's size, with the count that every compiler has. Refused although
// right until this session. A literal that holds a trigraph spelling is accepted too, with the front end's warning, which a verified test cannot name: TrigraphLengthTests in scripts/test_run_tests.py pins it. The twin:
// negative/constant_prefixed_lengths_wrong.cpp. The raw literal's function stands in headers/constant_prefixed_raw_length.h: scripts/mutate.py lexes no raw string literal
#include <cerastes.h>
#include "headers/constant_prefixed_raw_length.h"

void of_a_wide_literal() { [[maybe_unused]] char b[sizeof(L"ab")]; CERASTES_CHECK(sizeof b == 12); }
void of_a_utf8_literal() { [[maybe_unused]] char b[sizeof(u8"ab")]; CERASTES_CHECK(sizeof b == 3); }
