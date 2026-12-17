// expect: error postcondition @ L14
// twin: tests/vlibc/string_cxx_result_static_cast.cpp
// Pins: 0075 item 12 (C++): the positive claims `r == 1` of a cell `std::memset` set to 0: postcondition at the return
// Pre-registered from the S2 list of Audit V1 (record 0075 items 12 and 13), before any run: postcondition at the return [reasoned; the audit's probe c05 gives the verified twin]
#include <cstring>
#include <cerastes.h>
#include <cstddef>

char fill(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[4];
  char *q = static_cast<char *>(std::memset(a, 0, 4));
  return q[1];  // <- here
}
