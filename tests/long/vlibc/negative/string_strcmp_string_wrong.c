// expect: error postcondition @ L15
// mode: c23, c++20
// timeout: 900
// twin: tests/vlibc/string_strcmp_string.c
// Pins: 0075 item 14: the implication is reversed (`r == 0 || strlen(a) == strlen(b)`): a nonzero result does not make the lengths equal: postcondition at the return
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: postcondition at the return Moved to tests/long/ in M4.6 session 8 (record 0057, answer 3(a): timed out at the 300 s limit in 3 of 10 Linux nightly runs, 84 s and 75 s per mode under load on the workstation; the added timeout line moved the code down, so one of the two blank lines after the includes was removed and the expect line stays)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

int cmp_strings(const char *a, const char *b)
    CERASTES_REQUIRES(cerastes_string(a) && cerastes_string(b))
    CERASTES_ENSURES(r, cerastes_string(a) && cerastes_string(b) && (r == 0 || cerastes_strlen(a) == cerastes_strlen(b)))
{
  return strcmp(a, b);  // <- here
}
