// expect: rejected cerastes-unsupported_expression @ L8
// expect: frontend-warning real_and_imag_applied_to_real_value @ L8
// verify-options: -DASK=__real__
// twin: tests/scalar/real_word_longer_name.c
// Pins: record 0084 C6, question 2034: the word given by a macro of the command line stands in no file and is read after macro expansion
#include <cerastes.h>

int of_a_command_line_word() CERASTES_ENSURES(r, r == 1) { [[maybe_unused]] int x = 1; [[maybe_unused]] decltype(ASK x) y = x; y = 5; return x; }  // <- here
