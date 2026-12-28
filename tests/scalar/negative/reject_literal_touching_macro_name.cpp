// expect: rejected cerastes-ambiguous_source_text @ L22
// expect: rejected cerastes-ambiguous_source_text @ L23
// expect: rejected cerastes-ambiguous_source_text @ L24
// expect: rejected cerastes-ambiguous_source_text @ L25
// expect: rejected cerastes-ambiguous_source_text @ L26
// expect: rejected cerastes-ambiguous_source_text @ L28
// expect: rejected cerastes-ambiguous_source_text @ L29
// twin: tests/scalar/literal_before_macro_name.cpp
// Pins: question 2029, record 0074 item 18: in C++ a string or character literal that touches a macro's name is one token for the front end (a literal with a suffix) and two for g++ 16 (which ends the literal and
// expands the macro, with a warning), so a verified program could differ from the built one. Each claim is the front end's own, so only the refusal fails the test
#include <inttypes.h>
#include <cerastes.h>

#define S_(x) #x
#define XS(x) S_(x)
#define EMPTY
#define X
#define __sep , 7,
#define OTHER(a, b, ...) b
#define PICK(...) OTHER(__VA_ARGS__, 3, 0)

int of_a_system_header_macro() CERASTES_ENSURES(r, r == 10) { char b[sizeof(XS("%"PRId64))]; return sizeof(b); }  // <- here
int of_a_program_macro() CERASTES_ENSURES(r, r == 3) { return PICK("k"__sep); }  // <- here
int of_a_character_literal() CERASTES_ENSURES(r, r == 9) { char b[sizeof(XS('c'EMPTY))]; return sizeof(b); }  // <- here
int of_a_raw_literal() CERASTES_ENSURES(r, r == 7) { char b[sizeof(XS(R"()"X))]; return sizeof(b); }  // <- here
int of_a_prefixed_literal() CERASTES_ENSURES(r, r == 5) { char b[sizeof(XS(L""X))]; return sizeof(b); }  // <- here
int of_a_splice() CERASTES_ENSURES(r, r == 3) { return PICK("k"\
__sep); }  // <- here
#define JOINED PICK("k"__sep)  // <- here
int of_a_replacement_text() CERASTES_ENSURES(r, r == 3) { return JOINED; }
