// expect: rejected cerastes-ambiguous_source_text @ L8
// expect: rejected cerastes-ambiguous_source_text @ L13
// expect: native-ok
// twin: tests/scalar/literal_before_macro_name.cpp
// Pins: question 2029, an over-refusal: two apostrophes on one line of prose in an `#if 0` group of a C++ file are refused, although no compiler reads another program. The rule takes the text between them for a character literal and the
// `s` behind it for a name that touches it, without asking whether that name is a macro. gcc 16 and clang 21 accept the file. A using-declaration of a literal operator of the library is refused for the same reason (`""sv`). The same prose stays accepted in a C file (tests/scalar/literal_touching_macro_name_c.c)
#if 0
it's the caller's
#endif
#include <cerastes.h>
#include <string_view>

using std::literals::string_view_literals::operator""sv;

int f() CERASTES_ENSURES(r, r == 1) { return 1; }
