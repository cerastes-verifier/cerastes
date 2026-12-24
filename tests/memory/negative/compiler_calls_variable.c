// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/compiler_calls_near.c
// Pins: 0076 item 8, question 838: a variable of that name.  In C++ clang at -O2 writes a call of `memmove` for a loop that
// shifts an array, and the call goes to the address of the variable: the program crashes.  clang refuses the variable in C
// and gcc keeps the loop; the rule goes by the name alone.
#include <cerastes.h>

#ifdef __cplusplus
extern "C"
{
#endif
int memmove = 0;  // <- here
#ifdef __cplusplus
}
#endif

int main(void)
{
  return 0;
}
