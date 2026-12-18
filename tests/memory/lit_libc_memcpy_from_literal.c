// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a literal as the source of memcpy (a read range of its extent, 4 cells with the terminator) into a local array: the copied bytes are the literal's
// Pre-registered from record 0075 items 8, 10 and 12 (Part C1), before any run: verifies in both modes [UNCERTAIN: a literal where shape (B) expects a void * read range; the design decides whether the byte-range argument identifies it]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
int copy(void)
    CERASTES_ENSURES(r, r == 98)
{
  char buf[4];
  memcpy(buf, "abc", 4);
  return buf[1];
}
