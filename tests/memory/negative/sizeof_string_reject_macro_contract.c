// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_type @ L19
// mode: c23, c++20
// twin: tests/memory/sizeof_string.c
// Pins: `sizeof(NAME)` of the program's own string macro inside `CERASTES_CHECK` and inside `CERASTES_ENSURES` stays refused (accepted in code, and `sizeof NAME` passes in contracts; M8)
// Pre-registered from record 0078 item 8 (Part Z), before any run
#include <cerastes.h>
#include <stddef.h>

#define NAME "hello"

int checked(void)
{
  CERASTES_CHECK(sizeof(NAME) == 6);  // <- here
  return 0;
}

int ensured(void)
    CERASTES_ENSURES(r, r == (int)sizeof(NAME))  // <- here
{
  return 6;
}

int main(void)
{
  return 0;
}
