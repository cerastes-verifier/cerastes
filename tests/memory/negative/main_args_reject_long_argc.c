// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (home M8): `main(long argc, char **argv)`: argc must be an int, the entry is exactly (int, char **); both modes (EDG accepts it in C++ too)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (the front end accepts the form in both: probed on frozen/base with cerastes-fe)
#include <cerastes.h>
#include <stddef.h>

int main(long argc, char **argv)  // <- here
{
  return 0;
}
