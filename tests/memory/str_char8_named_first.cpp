// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0075 item 3 (A4, Audit B should-fix 1, fixed on frozen/b2): char8_t named first (a function with a const char8_t pointer and no atom), then a const unsigned char pointer with an atom: accepted (unsigned char is a character type whatever was interned first); the caller is on an unsigned char array
// Pre-registered from the orchestrator's message after Audit B, before any run on frozen/b2: verifies (twin: negative/str_char8_named_first_wrong_len.cpp); question 160 correction (b3 run): the char8_t function named its parameter and used it, `(void)s`, which is the lifetime error (use of an unowned pointer, also in C23); the parameter is unnamed now, no line moves, the pin is the mention of char8_t
#include <cerastes.h>
#include <stddef.h>

void uses_c8(const char8_t *)
{
  // (the parameter is unnamed: a use of an unowned pointer is a lifetime error)
}

size_t ulen(const unsigned char *s)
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

size_t use_ulen(void)
    CERASTES_ENSURES(r, r == 3)
{
  unsigned char buf[4] = {97, 98, 99, 0};
  return ulen(buf);
}
