// expect: error check @ L12
// mode: c23
// c-only: `register` on a parameter is ill-formed in C++17 and later
// twin: tests/memory/main_args_register.c
// Pins: 0075 item 17: the `register` entry with a claim program_start does not give (argc > 0)
// Pre-registered from record 0075 item 17 (Part M), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>

int main(register int argc, register char **argv)
{
  CERASTES_CHECK(argc > 0);  // <- here
  return argv[argc] != NULL;
}
