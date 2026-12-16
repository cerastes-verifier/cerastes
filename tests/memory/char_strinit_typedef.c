// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: Audit A's should-fix 3 (record 0075 item 2): a typedef'd element type (typedef char byte_t, typedef unsigned char ubyte_t) and a typedef'd array type (word_t) are read through to the character type
// Pre-registered from record 0075 item 2 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
typedef char byte_t;
typedef unsigned char ubyte_t;
typedef unsigned char word_t[4];

int typedefs(void)
    CERASTES_ENSURES(r, r == 0)
{
  byte_t b[] = "ab";
  ubyte_t c[3] = "\xff";
  word_t w = "\x80";
  CERASTES_CHECK(sizeof(b) == 3 && b[0] == 97 && b[2] == 0);
  CERASTES_CHECK(c[0] == 255 && c[2] == 0);
  CERASTES_CHECK(w[0] == 128 && w[1] == 0 && w[3] == 0);
  return b[2] + c[2] + w[3];
}
