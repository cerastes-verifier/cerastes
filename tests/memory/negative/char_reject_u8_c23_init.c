// expect: rejected cerastes-unsupported_declaration @ L11
// mode: c23
// c-only: in C++20 a u8 literal is a char8_t array (the .cpp pin) and does not initialize a char array
// twin: tests/memory/char_strinit_local.c
// Pins: 0075 item 2 (M8): in C23 a u8 string literal has the type char [N] (P93 (a): literal_kind UTF8 string literal, character_kind char), and char s[] = u8"abc" is a legal C23 initializer; the encoder identifies the ordinary literal by its literal_kind and refuses this one (M8: the edg-backend's choice in session 2, its report 2 says why). A C++20 u8 literal is char8_t and is the .cpp pin
// Pre-registered from record 0075 item 2 (Part A), before any run: rejected cerastes-unsupported_declaration at the marked line
#include <cerastes.h>
#include <stddef.h>
int f(void)
{
  [[maybe_unused]] char s[] = u8"abc";  // <- here
  return 0;
}
