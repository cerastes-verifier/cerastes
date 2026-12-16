// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 item 2 and item 3 (A4) (the orchestrator's third message, edg-backend-b3's char-type fix on frozen/b2): a char8_t mention first, then an array of uint8_t (unsigned char) initialized from a string literal: verified with its bytes
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes, before any run on frozen/b2: verifies (twin: negative/char_strinit_uint8_after_char8_wrong_byte.cpp); question 160 correction (b3 run): the char8_t function named its parameter and used it, `(void)s`, which is the lifetime error (use of an unowned pointer, also in C23); the parameter is unnamed now, no line moves, the pin is the mention of char8_t
#include <cerastes.h>
#include <stdint.h>

void uses_c8(const char8_t *)
{
  // (the parameter is unnamed: a use of an unowned pointer is a lifetime error)
}

int bytes()
    CERASTES_ENSURES(r, r == 195)
{
  uint8_t b[4] = "ab";
  CERASTES_CHECK(b[0] == 97 && b[1] == 98 && b[2] == 0 && b[3] == 0);
  return b[0] + b[1] + b[2] + b[3];
}
