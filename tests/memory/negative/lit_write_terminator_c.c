// expect: error permission @ L12
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a write of the terminator's cell through a pointer to "abc" (the cell is part of the literal)
// Pre-registered from record 0075 item 8 (Part C1), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void clobber(void)
{
  char *s = "abc";
  s[3] = 'x';  // <- here
}
