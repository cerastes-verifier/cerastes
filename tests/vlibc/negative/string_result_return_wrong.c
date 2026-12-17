// expect: error postcondition @ L14
// c-only: C converts a `void *` result implicitly; C++ does not (a C++ spelling is string_result_cast.c and string_cxx_result_static_cast.cpp)
// twin: tests/vlibc/string_result_implicit.c
// Pins: 0075 item 12: the `return memset(...)` form of the positive claims `r != a`: the result of `memset` is `s` (`__r == __s`), so the postcondition fails at the return
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the audit's probe b16 gives the verified twin]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

char *fill_return(char *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 4) && r != a)
{
  return memset(a, 0, 4);  // <- here
}
