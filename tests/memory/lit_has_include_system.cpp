// expect: verified
// expect: native-ok
// mode: c++20
// Pins: system headers that use __has_include internally (<stdlib.h>, <string>) stay accepted: only the operator written in a program's own file is refused
// Pre-registered from record 0075 item 10 (h), question 642 (probe h2.cpp) (Part C1), before any run: verifies in C++ (edg-backend-c3's probe h2.cpp: verified on frozen/c1c)
#include <cerastes.h>
#include <stdlib.h>
#include <string>
int one()
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
