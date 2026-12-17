// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 and 0075 item 14 (question 624): a macro of the program (`COPY_SIZE`, an ordinary non-keyword name) defined AFTER vlibc's `<string.h>` is no channel: no library file expands it, and the program uses it. (The probe m04's macro, `#define return return true ? false :`, is refused when it comes BEFORE the include: the pins string_macro_return.c and string_macro_return_identity.c.) The VeriFast memcpy port verifies. The twin is negative/string_macro_return_after_wrong.c (the read after the copy compared with the wrong byte); the rejected pins are negative/string_macro_return.c and string_macro_return_identity.c (the macro before the include)
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 5 (question 624), before any run on the fix: verifies in both modes (the macro is never expanded; string_memcpy_port.c verifies the same body)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
#define COPY_SIZE 7

void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  memcpy(buffer2, buffer1, COPY_SIZE);
  CERASTES_CHECK(buffer2[5] == '!');
}
