// expect: rejected cerastes-call_without_contract @ L12
// mode: c23, c++20
// twin: tests/memory/const_conv_find_string.c
// Pins: vlibc's `strchr` has no contract yet (record 0078 item 9, 1510: a vlibc side session); `find` of const_conv_find_string.c is the user's own
// Pre-registered from record 0078 item 9 (not built), before any run: today's refusal stays
#include <cerastes.h>
#include <stddef.h>
#include <string.h>

int f(const char *s)
{
  const char *p = (strchr)(s, 'a');  // <- here
  return p != NULL;
}
