// expect: error check @ L14
// mode: c23, c++20
// twin: tests/memory/main_args_globals.c
// Pins: 0075 item 17 with 0041 item 4: the global's initial value is 7, not 8: the check after program_start fails (the entry's global rows are exact)
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line FIRST-RUN CORRECTION (question 160), source only, expect line and its verdict unchanged: the first run printed EDG warning #550 (`total` set but never used), a front-end diagnostic fails a verify test; the result now reads `total`.
#include <cerastes.h>
#include <stddef.h>

static int g = 7;
static int total;

int main(int argc, char **argv)
{
  CERASTES_CHECK(g == 8 && total == 0);  // <- here
  total = argc;
  CERASTES_CHECK(total == argc && g == 7 && argv[argc] == NULL);
  if (argv[argc] != NULL) {
    return 1;
  }
  return (g - 7) + (total != argc);
}
