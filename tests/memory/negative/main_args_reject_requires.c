// expect: rejected cerastes-contract_on_main @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (0011 item 7): a requires on the new main stays refused (nothing calls main: the precondition would never be checked)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv) CERASTES_REQUIRES(argc >= 0)  // <- here
{
  CERASTES_CHECK(argv[argc] == NULL);
  return 0;
}
