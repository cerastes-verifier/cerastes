// expect: rejected cerastes-unsupported_type @ L21
// expect: rejected cerastes-unsupported_type @ L22
// expect: rejected cerastes-unsupported_type @ L23
// expect: rejected cerastes-unsupported_type @ L24
// expect: rejected cerastes-unsupported_type @ L25
// expect: rejected cerastes-unsupported_type @ L26
// expect: rejected cerastes-unsupported_declaration @ L27
// expect: rejected cerastes-unsupported_type @ L28
// expect: rejected cerastes-unsupported_type @ L29
// expect: rejected cerastes-unsupported_type @ L30
// expect: rejected cerastes-unsupported_type @ L31
// mode: c23, c++20
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C3 (the array-type sentence, question 2011; the gate over array types in `sizeof` reports, and at L of `of_a_list` the gate over arrays from a string): an array bound that is the size of `__FILE__` and its family is the length of the path that the command line spells, which the
// compilers' binary does not share; each claim is true of the path the harness passes, so only the refusal fails the test
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

#define WHERE __FILE__

void of_local(void) { [[maybe_unused]] char a[sizeof(__FILE__)]; CERASTES_CHECK(sizeof a > 40); }  // <- here
void of_static(void) { [[maybe_unused]] static char a[sizeof(__FILE__)]; CERASTES_CHECK(sizeof a > 40); }  // <- here
void of_base_file(void) { [[maybe_unused]] char a[sizeof(__BASE_FILE__)]; CERASTES_CHECK(sizeof a > 40); }  // <- here
void of_file_name(void) { [[maybe_unused]] char a[sizeof(__FILE_NAME__)]; CERASTES_CHECK(sizeof a > 20); }  // <- here
void of_a_macro(void) { [[maybe_unused]] char a[sizeof(WHERE)]; CERASTES_CHECK(sizeof a > 40); }  // <- here
void of_a_value(void) { [[maybe_unused]] int n = (int)sizeof(char[sizeof(__FILE__)]); CERASTES_CHECK(n > 40); }  // <- here
void of_a_list(void) { [[maybe_unused]] char b[] = __FILE__; CERASTES_CHECK(sizeof b > 40); }  // <- here
void of_the_date(void) { [[maybe_unused]] char a[sizeof(__DATE__)]; CERASTES_CHECK(sizeof a == 12); }  // <- here
void of_the_time(void) { [[maybe_unused]] char a[sizeof(__TIME__)]; CERASTES_CHECK(sizeof a == 9); }  // <- here
void of_the_stamp(void) { [[maybe_unused]] char a[sizeof(__TIMESTAMP__)]; CERASTES_CHECK(sizeof a > 20); }  // <- here
void of_the_version(void) { [[maybe_unused]] char a[sizeof(__VERSION__)]; CERASTES_CHECK(sizeof a > 5); }  // <- here
