// expect: error overflow @ L12
// mode: c23, c++20
// twin: tests/memory/main_args_end.c
// Pins: 0075 item 17: argc + 1 as an index overflows when argc is INT_MAX (program_start gives 0 <= argc and nothing above it): overflow at the operator, as for any int parameter
// Pre-registered from record 0075 item 17 (Part M), before any run: overflow at the marked line (the read's own rows are the previous test's)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
{
  CERASTES_CHECK(argv[argc] == NULL);
  int next = argc + 1;  // <- here
  return next > 0;
}
