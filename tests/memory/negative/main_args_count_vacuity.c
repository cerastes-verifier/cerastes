// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (vacuity of program_start): after the loop and its check a CERASTES_CHECK(false) must fail, so the entry's rows are satisfiable (S61 (e) s61_e_main_argvlive_vacuity_fail)
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  int count = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= argc && count == i)
  CERASTES_DECREASES(argc - i)
  while (i < argc) {
    if (argv[i] != NULL) {
      count++;
    }
    i++;
  }
  CERASTES_CHECK(count == argc);
  CERASTES_CHECK(false);  // <- here
  return count != argc;
}
