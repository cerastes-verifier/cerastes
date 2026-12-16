// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 item 3 (A4, edg-backend-b3's char-type fix on frozen/b2): a char8_t mention first (a function with a const char8_t pointer and no atom), then a const uint8_t pointer (unsigned char) with an atom: accepted; the caller is on a uint8_t array
// Pre-registered from the orchestrator's message after Audit B, before any run on frozen/b2: verifies (twin: negative/str_uint8_after_char8_wrong_len.cpp); question 160 correction (b3 run): the char8_t function named its parameter and used it, `(void)s`, which is the lifetime error (use of an unowned pointer, also in C23); the parameter is unnamed now, no line moves, the pin is the mention of char8_t
#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>

void uses_c8(const char8_t *)
{
  // (the parameter is unnamed: a use of an unowned pointer is a lifetime error)
}

size_t u8len(const uint8_t *s)
    CERASTES_REQUIRES(cerastes::string(s))
    CERASTES_ENSURES(r, cerastes::string(s) && r == cerastes::strlen(s))
{
  size_t i = 0;
  CERASTES_INVARIANT(i <= cerastes::strlen(s))
  CERASTES_DECREASES(cerastes::strlen(s) - i)
  while (s[i] != 0) {
    i++;
  }
  return i;
}

size_t use_u8len(void)
    CERASTES_ENSURES(r, r == 3)
{
  uint8_t buf[4] = {97, 98, 99, 0};
  return u8len(buf);
}
