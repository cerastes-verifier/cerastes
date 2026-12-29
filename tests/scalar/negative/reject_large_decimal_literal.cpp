// expect: rejected cerastes-ambiguous_source_text @ L15
// expect: rejected cerastes-ambiguous_source_text @ L16
// expect: rejected cerastes-ambiguous_source_text @ L17
// expect: rejected cerastes-ambiguous_source_text @ L18
// expect: rejected cerastes-ambiguous_source_text @ L19
// expect: rejected cerastes-ambiguous_source_text @ L20
// expect: rejected cerastes-ambiguous_source_text @ L21
// expect: rejected cerastes-ambiguous_source_text @ L22
// mode: c++20
// twin: tests/scalar/literal_above_long_max_written_unsigned.c
// Pins: question 2038 (A): a decimal integer above 9223372036854775807 without a `u` is `__int128` for g++ and an unsigned 64-bit type for clang and the front end; refused wherever C++ code writes it, evaluated or not, with any `l` suffix, with
// digit separators. A macro of the program that expands to a bare number: reject_large_decimal_literal_macro.cpp. Each claim is the front end's own, so only the refusal fails the test (g++ 16 returns other values)
#include <cerastes.h>

int of_a_value() CERASTES_ENSURES(r, r == 1) { return ~9223372036854775808 > 0 ? 1 : 0; }  // <- here
unsigned long of_a_size() CERASTES_ENSURES(r, r == 8) { return sizeof(9223372036854775808); }  // <- here
unsigned long of_an_l_suffix() CERASTES_ENSURES(r, r == 8) { return sizeof(9223372036854775808L); }  // <- here
unsigned long of_an_ll_suffix() CERASTES_ENSURES(r, r == 8) { return sizeof(18446744073709551615LL); }  // <- here
unsigned long of_digit_separators() CERASTES_ENSURES(r, r == 8) { return sizeof(9'223'372'036'854'775'808); }  // <- here
unsigned long of_a_bound() CERASTES_ENSURES(r, r == 8) { char b[sizeof(9223372036854775808)]; return sizeof(b); }  // <- here
unsigned long of_a_deduced_type() CERASTES_ENSURES(r, r == 8) { [[maybe_unused]] auto x = 9223372036854775808; return sizeof(x); }  // <- here
unsigned long of_decltype() CERASTES_ENSURES(r, r == 8) { [[maybe_unused]] decltype(18446744073709551615) x = 0; return sizeof(x); }  // <- here
