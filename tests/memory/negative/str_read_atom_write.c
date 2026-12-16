// expect: error permission @ L13
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3: the read atom is a read share: a store through the parameter has no permission
// Pre-registered from record 0075 item 3 (Part B), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

void poke(char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  s[0] = 'x';  // <- here
}
