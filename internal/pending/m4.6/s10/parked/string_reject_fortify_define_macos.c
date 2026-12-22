// expect: rejected cerastes-call_without_contract @ L16
// expect: frontend-warning bad_macro_redef @ L7
// c-only: the fortified <secure/_string.h> expansion is C only (record 0075 item 14); platform: macos
// twin: tests/vlibc/string_memcpy_port.c
// Pins: Audit A1 S4: on macOS the driver passes -D_FORTIFY_SOURCE=0, a program's `#define _FORTIFY_SOURCE 2` before <string.h> turns Apple's fortified `memcpy` macro back on (`__builtin___memcpy_chk`, no contract): refused at the CALL (`call_without_contract`), and EDG warns #47 (`bad_macro_redef`) at the redefinition. The define is a `#define` operand: never `config_macro_read`. CANNOT RUN ON LINUX: the CI after the owner's push is its first run
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): read from record 0075 item 14 and Audit A1 S4/N1 (internal/pending/m4.6/s8/audits/auditor-report-a-1.md); no macOS run exists. The test-mutator confirms or corrects the line on the c1 build (question 160).
#define _FORTIFY_SOURCE 2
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
