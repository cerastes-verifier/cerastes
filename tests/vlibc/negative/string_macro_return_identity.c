// expect: rejected cerastes-program_macro_in_system_file @ L6
// mode: c23, c++20
// twin: tests/vlibc/string_macro_return_after.c
// Pins: 0011 item 4 (question 624; the strict reading, C23 7.1.2): the macro named like a KEYWORD with the same replacement text (`#define return return`) changes nothing a compiler sees, and the program is still refused: the shim's helpers and glibc's/libc++'s `return`s expand it. It compiles in C and in C++, so it runs in both modes (the m04 rewrite does not in C++)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#define return return  // <- here
#include <string.h>
#undef return
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  char b[4] = "abc";
  memcpy(a, b, 4);
  CERASTES_CHECK(a[0] == 'a');
}
