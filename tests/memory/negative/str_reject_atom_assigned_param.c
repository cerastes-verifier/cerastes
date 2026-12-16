// expect: rejected cerastes-string @ L9
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A10 of part-b-encoder.md, tag string, home M8): the atom is over a parameter the function never assigns; this one is stepped by ++ in the body: refused at the parameter's declaration
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

size_t f(const char *s)  // <- here
    CERASTES_REQUIRES(cerastes_string(s))
{
  s++;
  return 0;
}
