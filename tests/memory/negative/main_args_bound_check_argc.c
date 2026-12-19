// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/main_args_bound.c
// Pins: 0075 item 17: CERASTES_CHECK(argc > 0): program_start gives only 0 <= argc, so argc may be 0 and the check fails
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= argc)
  CERASTES_DECREASES(argc - n)
  while (n < argc) {
    n++;
  }
  CERASTES_CHECK(n == argc && argv[argc] == NULL);
  CERASTES_CHECK(argc > 0);  // <- here
  if (argv[argc] != NULL) {
    return 1;
  }
  return n;
}
