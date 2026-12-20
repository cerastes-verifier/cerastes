// expect: error permission @ L13
// mode: c23
// c-only: a string literal has type char[4] in C and const char[4] in C++, so the program is not C++
// A string literal is read-only storage: a write through a pointer to it fails.
// Derived from tests/memory/negative/lit_write_deref_offset_c.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

void clobber(void)
{
  char *s = "abc";
  *(s + 1) = 'y';
}
// end::source[]
