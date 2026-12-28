// expect: verified
// expect: native-ok
// Pins: record 0020 question 1615 and record 0084 C1, C3: a program that only includes <filesystem> is accepted: what the library's own headers hold is not the program's (auditor report 15)
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <filesystem>
#include <cerastes.h>

int returns_its_argument(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return n;
}
