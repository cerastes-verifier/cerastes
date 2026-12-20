// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/vlibc/string_subobject_row_strcpy.c
// Pins: 0075 item 14, Audit A1's S1: `strcpy(m[0], ...)` into one row of `char m[2][4]`: the compiler's object size of the destination (type 1) is the row, and the range the call needs ends at the row's end: a seven-character source (eight bytes) is over the row's four, though the array has eight: permission at the call
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: permission at the marked call and no other error, in both modes [reasoned from the auditor's probes over.c and over2b.c, which gave exactly that in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void row_strcpy(void)
{
  char m[2][4];
  strcpy(m[0], "abcdefg");  // <- here
  CERASTES_CHECK(m[0][2] == 'c');
}
