// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_unnamed.c
// Pins: 0075 item 17: the same unnamed entry with a wrong claim about the global (PREDICTION: see main_args_unnamed.c)
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line (prediction)
#include <cerastes.h>
#include <stddef.h>

static int g = 7;

int main(int, char **)
{
  CERASTES_CHECK(g == 8);  // <- here
  return g - 7;
}
