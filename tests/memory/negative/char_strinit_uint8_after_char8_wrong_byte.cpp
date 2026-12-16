// expect: error check @ L17
// mode: c++20
// twin: tests/memory/char_strinit_uint8_after_char8.cpp
// Pins: 0075 item 2: the twin of char_strinit_uint8_after_char8.cpp: the fourth element of uint8_t b[4] = "ab" is zero
// Pre-registered from the orchestrator's message after the re-read of the encoder fixes, before any run on frozen/b2: check at the marked line; question 160 correction (b3 run): the char8_t function named its parameter and used it, `(void)s`, which is the lifetime error (use of an unowned pointer, also in C23); the parameter is unnamed now, no line moves, the pin is the mention of char8_t
#include <cerastes.h>
#include <stdint.h>

void uses_c8(const char8_t *)
{
  // (the parameter is unnamed: a use of an unowned pointer is a lifetime error)
}

int bytes()
{
  uint8_t b[4] = "ab";
  CERASTES_CHECK(b[3] == 1);  // <- here
  return b[2];
}
