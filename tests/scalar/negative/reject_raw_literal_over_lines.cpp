// expect: rejected cerastes-ambiguous_source_text @ L12
// expect: rejected cerastes-ambiguous_source_text @ L14
// expect: rejected cerastes-ambiguous_source_text @ L21
// expect: frontend-warning white_space_inside_splice @ L21
// mode: c++20
// twin: tests/scalar/literal_raw_over_lines.cpp
// Pins: question 2025, its third case and the blanks behind a backslash: a raw string literal that goes over a line's end in a directive keeps another content for the front end than for gcc and clang, and so does one that holds a backslash, blanks
// and a line's end anywhere (gcc drops the blanks). Each claim is the front end's own; g++ 16 returns 4, 5 and 6 where the claims are 5, 3 and 7
#include <cerastes.h>

#define ID(x) x
#define OVER R"(a
b)"
#define JOINED R"(a\
b)"

unsigned long of_a_macro_over_two_lines() CERASTES_ENSURES(r, r == 5) { char b[sizeof(OVER)]; return sizeof(b); }
unsigned long of_a_backslash_and_a_line_end() CERASTES_ENSURES(r, r == 3) { char b[sizeof(JOINED)]; return sizeof(b); }

unsigned long of_blanks_behind_a_backslash() CERASTES_ENSURES(r, r == 7) {
    char b[sizeof(ID(R"(a\ 	
b)"))];
    return sizeof(b);
}
