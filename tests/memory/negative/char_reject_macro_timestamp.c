// expect: rejected cerastes-unsupported_declaration @ L10
// mode: c23, c++20
// twin: tests/memory/char_strinit_local.c
// Pins: Audit A's B1 (record 0075 item 2: a literal that a macro expansion produces is refused, M8): char t[] = __TIMESTAMP__; the bytes are the modification time of the source file, a fact about the compiler run and not about the program, so the array is refused
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char t[] = __TIMESTAMP__;  // <- here
  return 0;
}
