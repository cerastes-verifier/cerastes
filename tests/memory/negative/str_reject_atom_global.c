// expect: rejected cerastes-string @ L12
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 and "Not built" (M8): a string atom on anything but a parameter: a global pointer in a requires
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

const char *g_s;

size_t f(void)
    CERASTES_REQUIRES(cerastes_string(g_s))  // <- here
{
  return 0;
}
