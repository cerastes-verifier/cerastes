// expect: error permission @ L13
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: the literal is read first (a share is held) and then written: the write still needs full permission
// Pre-registered from record 0075 item 8 (Part C1), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
int clobber(void)
{
  char *s = "abc";
  int c = s[0];
  s[0] = 'x';  // <- here
  return c;
}
