// expect: rejected cerastes-unsupported_declaration @ L12
// mode: c23, c++20
// twin: tests/memory/compiler_knows_near.c
// Pins: 0076 item 8, question 839: the C++ runtime that clang++ links reads `stdout` by name before `main`, finds this
// variable in place of the stream, and the program crashes.  A variable is refused as a function is.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
{
#endif
int stdout = 3;  // <- here
#ifdef __cplusplus
}
#endif

int main(void)
{
  return 0;
}
