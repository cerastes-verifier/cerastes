// expect: rejected cerastes-unsupported_declaration @ L8
// mode: c23, c++20
// twin: tests/memory/char_strinit_global.c
// Pins: Audit A's B1 (record 0075 item 2: a literal that a macro expansion produces is refused, M8): a static global initialized from adjacent __DATE__ and __TIME__ literals is refused
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
static char stamp[] = __DATE__ " " __TIME__;  // <- here

int main(void)
{
  return stamp[0] - stamp[0];
}
