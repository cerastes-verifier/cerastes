// expect: error permission @ L12
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a write through char *s = "abc" (C only: in C++ a literal is const char[4]): permission, 'writes to a string literal' (S61 (b) s61_b_write_fail; the holder has write / 2 or less of the cell)
// Pre-registered from record 0075 item 8 (Part C1), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>
void clobber(void)
{
  char *s = "abc";
  s[0] = 'x';  // <- here
}
