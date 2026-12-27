// expect: error postcondition @ L12
// twin: tests/scalar/constant_written_library_filesystem.cpp
// Pins: record 0020 question 1615: the same with a claim that is false
// Pre-registered from record 0084 (C1, C3) before half B's encoder exists
#include <filesystem>
#include <cerastes.h>

int returns_its_argument(int n)
    CERASTES_REQUIRES(n == 1)
    CERASTES_ENSURES(r, r == 2)
{
  return n;  // <- here
}
