// expect: error permission @ L12
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: main holds the literal's atoms from program_start (a share each) and still cannot write through a literal
// Pre-registered from record 0075 items 8 and 9 (Part C1), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  char *s = "abc";
  *s = 'x';  // <- here
  return 0;
}
