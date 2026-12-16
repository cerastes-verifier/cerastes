// expect: rejected cerastes-string @ L10
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A10, tag string, home M8): the parameter with an atom has its address taken: refused at the parameter's declaration
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
// Pre-run correction (first run, question 160): in c++20 the unused local pp drew warning 550-D (set but never used) at L12; pp is used now so the pin names one cause in both modes
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)  // <- here
    CERASTES_REQUIRES(cerastes_string(s))
{
  const char **pp = &s;
  return pp != 0 ? 0 : 1;
}
