// expect: error check @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17 (vacuity of program_start): CERASTES_CHECK(false) after a well-formed start must fail, so the entry's rows do not make the program vacuous
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  CERASTES_CHECK(argc >= 0);
  CERASTES_CHECK(argv[argc] == NULL);
  CERASTES_CHECK(false);  // <- here
  return argv[argc] != NULL;
}
