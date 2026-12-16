// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/str_upcase.c
// Pins: 0075 item 6 (the share lent): a function holding only the read atom of a char * calls upcase, whose owned atom needs write permission
// Pre-registered from record 0075 item 6 (Part B), before any run: permission at the marked line
#include <cerastes.h>
#include <stddef.h>

void upcase(char *s)
    CERASTES_REQUIRES(cerastes_owns_string(s))
    CERASTES_ENSURES(cerastes_owns_string(s));

void shout(char *s)
    CERASTES_REQUIRES(cerastes_string(s))
    CERASTES_ENSURES(cerastes_string(s))
{
  upcase(s);  // <- here
}
