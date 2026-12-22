// expect: rejected cerastes-call_without_contract @ L15
// c-only: the fortified <secure/_string.h> expansion is C only (record 0075 item 14); platform: macos
// twin: tests/vlibc/string_memcpy_port.c
// Pins: Audit A1 S4: on macOS a program's `#undef _FORTIFY_SOURCE` before <string.h> removes the driver's -D_FORTIFY_SOURCE=0, Apple's <_types.h> then defaults it to 2 and the fortified `memcpy` macro is back: refused at the call (`call_without_contract`). The `#undef` is an operand: never `config_macro_read`. CANNOT RUN ON LINUX: the CI after the owner's push is its first run
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): read from record 0075 item 14 and Audit A1 S4; no macOS run exists. UNSURE whether EDG accepts an `#undef` of a command-line macro without a diagnostic. The test-mutator confirms or corrects the line on the c1 build (question 160).
#undef _FORTIFY_SOURCE
#include <string.h>
#include <cerastes.h>
#include <stddef.h>

void copy(void)
{
  char a[8] = "abc";
  char b[8];
  memcpy(b, a, 8);
  CERASTES_CHECK(b[0] == 'a');
}
