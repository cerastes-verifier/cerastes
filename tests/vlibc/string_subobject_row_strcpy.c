// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14, Audit A1's S1: `strcpy(m[0], ...)` into one row of `char m[2][4]`: the compiler's object size of the destination (type 1) is the row, and the range the call needs ends at the row's end: a three-character source (four bytes with the terminator) fits the row; the bytes read back (`m[0][2] == 'c'`)
// Pre-registered from record 0075 item 14 and Audit A1's S1 (session 8), before any run: verifies in both modes [reasoned from the auditor's probes fit.c and fit2b.c, which verified in C23 on frozen/a; no run of this file yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void row_strcpy(void)
{
  char m[2][4];
  strcpy(m[0], "abc");
  CERASTES_CHECK(m[0][2] == 'c');
}
