// expect: rejected cerastes-string @ L14
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 "Not built" (M8, with the string in a structure): a string atom on a member array of a structure
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
#include <cerastes.h>
#include <stddef.h>

struct rec {
  char name[8];
};

size_t f(struct rec *p)
    CERASTES_REQUIRES(cerastes_string(p->name))  // <- here
{
  (void)p;
  return 0;
}
