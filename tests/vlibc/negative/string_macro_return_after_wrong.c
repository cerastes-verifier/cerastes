// expect: error check @ L16
// mode: c23, c++20
// twin: tests/vlibc/string_macro_return_after.c
// Pins: 0011 item 4 and 0075 item 14 (question 624): the positive with ONE seeded fault, the byte read after the copy compared with `'?'` instead of `'!'`: the check fails, so the program with the macro after the include is really verified
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 5 (question 624), before any run on the fix: `error check` at the check (the same as string_memcpy_port_wrong.c)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
#define COPY_SIZE 7

void test(void)
{
  char buffer1[7] = "Hello!";
  char buffer2[7];
  memcpy(buffer2, buffer1, COPY_SIZE);
  CERASTES_CHECK(buffer2[5] == '?');  // <- here
}
