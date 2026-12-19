// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (home M8): `main(int argc, const char **argv)` is not char ** (not compatible, C23 5.1.2.3.2): refused; both modes (EDG accepts it in C++ too)
// Pre-registered from record 0075 item 17 (Part M), before any run: rejected at the marked line, both modes (the front end accepts the form in both: probed on frozen/base with cerastes-fe)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, const char **argv)  // <- here
{
  return 0;
}
