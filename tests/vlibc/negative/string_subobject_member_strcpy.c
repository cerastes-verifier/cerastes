// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/vlibc/string_subobject_member_strcpy.c
// Pins: 0075 item 14, Audit A1's S1: `strcpy(s.a, ...)` into the member array `char a[4]` that the member `b` follows: the range ends at the member's end: a seven-character source (eight bytes) is over `a`'s four, though `s` has eight: permission at the call
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: permission at the marked call and no other error, in both modes [reasoned from the auditor's probes over.c and over2b.c, which gave exactly that in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S
{
  char a[4];
  char b[4];
};

void member_strcpy(void)
{
  struct S s;
  strcpy(s.a, "abcdefg");  // <- here
  CERASTES_CHECK(s.a[2] == 'c');
}
