// expect: rejected cerastes-unsupported_declaration @ L9
// mode: c++20
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2 (M8; a listed deviation of session 2, decided by the consumer rule: no consumer in the plan's section 1): a C++ raw string literal into a char array is refused (the encoder accepts only an ordinary, non-raw literal)
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
int f()
{
  [[maybe_unused]] char s[] = R"(abc)";  // <- here
  return 0;
}
