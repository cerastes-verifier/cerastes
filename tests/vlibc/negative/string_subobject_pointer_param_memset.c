// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/vlibc/string_subobject_pointer_param_memset.c
// Pins: 0075 item 14, Audit A1's S1: `memset(s->a, 'x', n)` through an owned pointer parameter (`owns(*s)`) into the member array `char a[4]` of `*s`: the range ends at the member's end: five bytes are over `a`'s four, though `*s` has eight: permission at the call
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: permission at the marked call and no other error, in both modes [reasoned from the auditor's probes over.c and over2b.c, which gave exactly that in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct S
{
  char a[4];
  char b[4];
};

void pointer_param_memset(struct S* s)
    CERASTES_REQUIRES(cerastes_owns(*s))
    CERASTES_ENSURES(cerastes_owns(*s))
{
  memset(s->a, 'x', 5);  // <- here
  CERASTES_CHECK(s->a[3] == 'x');
}
