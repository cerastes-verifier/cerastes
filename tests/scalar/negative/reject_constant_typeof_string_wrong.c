// expect: rejected cerastes-unsupported_expression @ L7
// c-only: in C++ `__typeof__("abc")` is a reference type
// twin: tests/scalar/constant_written_forms.c
// Pins: record 0084 C3 (i): the length of a `__typeof__` of a string is computed by the front end and written nowhere: refused at a file-scope variable that nothing reads
#include <cerastes.h>

__typeof__("abc") s = "xyz";  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
