// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_no_paste_one_letter_names.c
// Pins: the c3 differential: `CAT(un, ix)` forms the macro `unix` (group A: cerastes defines it in the strict modes, gcc and clang do not) and the `#if` expands it: refused at the `#if` line through the invocation record (route (c)), not through the formed-name route
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c4 is not frozen yet): route (c), the expansion record: `unix`/`linux` are expanded where the paste forms them, and the record is rooted at the CAT invocation in the program's text, so the line of the use is refused (the formed-name route no longer names them: c4). `platform: linux` because on macOS cerastes defines neither name and the program would verify there. The test-mutator confirms the line on the next frozen build (question 160).
#include <cerastes.h>
#define CAT(a, b) a##b
#if CAT(un, ix) > 0
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return SEEN;
}
