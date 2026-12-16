// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A4, tag string, home M8): cerastes_string on a pointer to wchar_t (a wide character type)
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const wchar_t *w)
    CERASTES_REQUIRES(cerastes_string(w))  // <- here
{
  (void)w;
  return 0;
}
