// A verified header of constant_prefixed_lengths.cpp: the raw literal's function, apart from the test because scripts/mutate.py lexes no raw string literal
#include <cerastes.h>

void of_a_raw_literal() { [[maybe_unused]] char b[sizeof(R"(ab)")]; CERASTES_CHECK(sizeof b == 3); }
