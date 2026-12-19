// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (home M8): `main(int argc, char **argv, char **envp)` is not the entry: any other parameter list of main is refused
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (prediction: the front end accepts a third parameter in both)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv, char **envp)  // <- here
{
  return 0;
}
