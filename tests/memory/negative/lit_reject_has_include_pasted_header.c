// expect: rejected cerastes-unsupported_expression @ tests/memory/negative/headers/lit_has_include_pasted.h:L2
// mode: c23, c++20
// twin: tests/memory/lit_has_paste_not_a_file_query.c
// Pins: record 0075 item 10 (l), question 647: the pasted operator evaluated in a quoted header of the program (a verified file): refused at the header's #if line, both modes; the main file only includes it and reads the result
// Expectation from the side session's design (the root of the evaluation lies in the header, a verified file), written before this test's first run
#include <cerastes.h>
#include "headers/lit_has_include_pasted.h"

int main(void)
{
  return HAVE_BIN;
}
