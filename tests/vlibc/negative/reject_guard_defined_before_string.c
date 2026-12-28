// expect: rejected cerastes-call_without_contract @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_memcpy_adjacent.c
// Pins: 0083 item 4 (b): with VLIBC_STRING_H defined first the platform's <string.h> is read all the same (memcpy is declared) and no contract of vlibc's is
// Pre-registered from record 0083 item 4 (b), before any run of this file: call_without_contract at the call
#define VLIBC_STRING_H
#include <string.h>
#include <cerastes.h>

void f(void)
{
  char a[4] = {0};
  char b[4] = {0};
  memcpy(a, b, sizeof a);  // <- here
}
