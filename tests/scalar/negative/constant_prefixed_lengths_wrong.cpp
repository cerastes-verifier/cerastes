// expect: error check @ L8
// expect: error check @ L9
// expect: error check @ L10
// twin: tests/scalar/constant_prefixed_lengths.cpp
// Pins: record 0084 C3 (ii): the accepted length is the compilers', so a claim of another one is reported
#include <cerastes.h>

void of_a_wide_literal() { [[maybe_unused]] char b[sizeof(L"ab")]; CERASTES_CHECK(sizeof b == 3); }  // <- here
void of_a_utf8_literal() { [[maybe_unused]] char b[sizeof(u8"ab")]; CERASTES_CHECK(sizeof b == 4); }  // <- here
void of_a_raw_literal() { [[maybe_unused]] char b[sizeof(R"(ab)")]; CERASTES_CHECK(sizeof b == 4); }  // <- here
