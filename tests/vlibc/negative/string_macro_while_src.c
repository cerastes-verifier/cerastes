// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c23
// c-only: a vlibc source file is verified only as C (libvlibc is compiled as C; record 0075 item 15)
// twin: tests/vlibc/string_src.c
// Pins: 0011 item 4 and 0075 item 15 (question 624): vlibc's own source, `#include <../src/string.c>` (a vlibc source file, verified against the header's contracts), must be read as written: a program macro named like a keyword (`#define while while`, an identity here; `while` is not an identifier of any annotation, so the macro rule of decision 0008 does not already refuse it, unlike `i` or `dest`) is invoked by the source's loops, so the bodies verified against the contract could be a different program. Refused at the `#define`
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define while while  // <- here
#include <../src/string.c>

int use(int x)
    CERASTES_REQUIRES(0 <= x && x <= 10)
{
  return x;
}
