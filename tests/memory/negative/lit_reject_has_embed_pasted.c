// expect: rejected cerastes-unsupported_expression @ L9
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: `__has_embed` formed by pasting (`H(embed)`): whether a file can be embedded is a fact of the machine that verifies; refused at the #if, both modes (the front end evaluates the operator in C++20 too)
// Expectation from the side session's probes r3.c (C23) and cxx.cpp (the C++20 record), written before this test's first run
#include <cerastes.h>
#include <stddef.h>
#define H(x) __has_##x
#if H(embed)("../headers/lit_embed_data.bin")  // <- here
int f(void) { return 1; }
#else
int f(void) { return 2; }
#endif
