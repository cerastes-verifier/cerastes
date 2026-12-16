// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/str_upcase_caller.c
// Pins: 0075 item 3: what the caller learns about the characters is the two restated rows only: buf[0] == 'A' after upcase is not provable
// Pre-registered from record 0075 item 3 (Part B), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

void upcase(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s));

void after(void)
{
  char buf[4] = "abc";
  upcase(buf);
  CERASTES_CHECK(buf[0] == 'A');  // <- here
}
