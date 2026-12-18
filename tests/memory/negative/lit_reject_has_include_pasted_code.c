// expect: rejected cerastes-unsupported_expression @ L11
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: the front end evaluates `__has_include` outside an #if too (a GNU and clang extension: here a function's result), so a pasted operator in code is the same file query: refused at the line of the expression that evaluates it, both modes
// Expectation from the side session's probe r5.c (refused at the return line on side-has-include's build; accepted on the base), written before this test's first run
#include <cerastes.h>
#include <stddef.h>
#define H(x) __has_##x
int f(void)
{
  return H(include)("../headers/lit_embed_data.bin");  // <- here
}
