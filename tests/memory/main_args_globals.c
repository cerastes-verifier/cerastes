// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 17 with 0041 item 4: program_start takes argc and argv after the globals' rows: a global with an initializer and a zero-initialized static are read after program_start, and argc is stored into one
// Pre-registered from record 0075 item 17 (Part M), before any run: verifies in both modes FIRST-RUN CORRECTION (question 160), source only, expect line and its verdict unchanged: the first run printed EDG warning #550 (`total` set but never used), a front-end diagnostic fails a verify test; the result now reads `total`.
#include <cerastes.h>
#include <stddef.h>

static int g = 7;
static int total;

int main(int argc, char **argv)
{
  CERASTES_CHECK(g == 7 && total == 0);
  total = argc;
  CERASTES_CHECK(total == argc && g == 7 && argv[argc] == NULL);
  if (argv[argc] != NULL) {
    return 1;
  }
  return (g - 7) + (total != argc);
}
