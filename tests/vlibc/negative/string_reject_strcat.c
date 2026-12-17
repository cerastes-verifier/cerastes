// expect: rejected cerastes-call_without_contract @ L14
// mode: c23, c++20
// twin: tests/vlibc/string_strlen_sites.c
// Pins: 0075 item 14 (plan, Part V pins): `strcat` is declared by the platform's `<string.h>` and by none of the six contracts: a call is `call_without_contract` at the call (the shim adds no contract it was not given; precedent vlibc/negative/reject_vlibc_realloc.c)
// Pre-registered from record 0075 items 12 to 14 (Part V1: byte-range routines, restrict on a library declaration, vlibc's <string.h>), before any run: call_without_contract at the call [reasoned from the contract text of fd179cd and the S61 (c) runs; no run yet]
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void join(void)
{
  char a[8] = "ab";
  char b[2] = "c";
  strcat(a, b);  // <- here
}
