// expect: verified
// expect: native-ok
// Pins: record 0020, question 1615: the refusal of a library class's size does not reach a program that only includes a header: the library's own `sizeof` is not the program's
#include <condition_variable>
#include <cerastes.h>

int returns_its_argument(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 1)
{
  return n;
}
