// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/vlibc/string_subobject_element_memset.c
// Pins: 0075 item 14, Audit A1's S1: `memset(v[1].a, 0, n)` into the member array `char a[3]` of the element `v[1]` of an array of structs (an `int` precedes it): the range ends at the member's end: four bytes are over `a`'s three: permission at the call
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: permission at the marked call and no other error, in both modes [reasoned from the auditor's probes over.c and over2b.c, which gave exactly that in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

struct P
{
  int n;
  char a[3];
};

void element_memset(void)
{
  struct P v[2] = {{0, {1, 1, 1}}, {0, {1, 1, 1}}};
  memset(v[1].a, 0, 4);  // <- here
  CERASTES_CHECK(v[1].a[2] == 0);
}
