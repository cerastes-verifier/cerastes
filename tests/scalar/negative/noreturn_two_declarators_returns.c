// expect: error noreturn @ L20
// c-only: _Noreturn is the C11 keyword; C++ has no such keyword (the attribute is [[noreturn]])
// twin: tests/scalar/noreturn_two_declarators.c
// Pins: 0015 item 4 and the fork's 0037: the SECOND declarator of a `_Noreturn` declaration is not to return either; `stop` reaches its closing brace when `code` is 0
#include <stdlib.h>
#include <cerastes.h>

_Noreturn void bail(void), stop(int code);

void bail(void)
{
  abort();
}

void stop(int code)
{
  if (code != 0) {
    abort();
  }
}  // <- here
