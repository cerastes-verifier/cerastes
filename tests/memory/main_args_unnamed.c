// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17: unnamed parameters `int main(int, char **)` are the entry too (the program_start rows are about the formals, named or not); a global is read after program_start (PREDICTION: edg-backend-m's design may refuse unnamed parameters, then this test becomes a rejected pin)
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes (prediction)
#include <cerastes.h>
#include <stddef.h>

static int g = 7;

int main(int, char **)
{
  CERASTES_CHECK(g == 7);
  return g - 7;
}
