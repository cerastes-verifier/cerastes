// expect: rejected cerastes-unsupported_expression @ L13
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (0041 item 4; home M8): a call of the new main stays refused
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line (both modes: EDG accepts the call in C++ too)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv);

int again(int argc, char **argv)
{
  return main(argc, argv);  // <- here
}

int main(int argc, char **argv)
{
  CERASTES_CHECK(argv[argc] == NULL);
  return argc;
}
