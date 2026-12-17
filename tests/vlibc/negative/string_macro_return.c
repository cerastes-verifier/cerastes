// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23
// c-only: in C++ the rewritten `return` of the shim's helper reaches another rejection first (probed on frozen/v2p: cerastes-unsupported_expression at the shim's line 46); the C++ shape of the rule is string_macro_return_identity.c
// twin: tests/vlibc/string_macro_return_after.c
// Pins: 0011 item 4 (question 624; probe m04, the unsound shape of V1's header): `#define return return true ? false :` before vlibc's `<string.h>` rewrites the bodies of the header's helpers (`__vlibc_bytes_equal` becomes a function returning `true ? false : (...)`), so the trusted memcpy contract claimed something false and `CERASTES_CHECK(0)` after a memcpy verified. The shim is a LIBRARY file (decision 0046), not a system one, so this is the rule's library-file case. Refused at the `#define`. C only: in C++ the rewritten helper meets another rejection first (cerastes-unsupported_expression at the shim's line 46, probed on frozen/v2p)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#define return return true ? false :  // <- here
#include <string.h>
#undef return
#include <cerastes.h>
#include <stddef.h>

void f(void)
{
  char a[4];
  char b[4] = "abc";
  memcpy(a, b, 4);
  CERASTES_CHECK(0);
}
