// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L15
// expect: frontend-warning trigraph_ignored @ L15
// twin: tests/scalar/constant_written_string_lengths.c
// Pins: record 0084 C3 (ii), re-read E2 (should-fix 3): the length of a literal with a prefix, of a raw literal and of one that holds a trigraph spelling is
// refused in an array bound although every compiler agrees on it (fail closed: the text reader takes ordinary literals only). Its home is half B's next session,
// which may lift it. Each claim is the right length, so only the refusal fails the test
#include <cerastes.h>

void of_a_wide_literal() { [[maybe_unused]] char b[sizeof(L"ab")]; CERASTES_CHECK(sizeof b == 12); }  // <- here
void of_a_utf8_literal() { [[maybe_unused]] char b[sizeof(u8"ab")]; CERASTES_CHECK(sizeof b == 3); }  // <- here
void of_a_raw_literal() { [[maybe_unused]] char b[sizeof(R"(ab)")]; CERASTES_CHECK(sizeof b == 3); }  // <- here
void of_a_trigraph_spelling() { [[maybe_unused]] char b[sizeof("??=")]; CERASTES_CHECK(sizeof b == 4); }  // <- here
