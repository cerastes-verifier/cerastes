// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c23; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624; probe z05, the briefing's second shape): the contract of `lie` is in the program's own file and only the BODY is injected through the macro into `<stdio.h>`'s position, so refusing contracts in system files would not close it. The program's declaration `int lie(int x) ensures r == 1;` is trusted as a bodiless one while the body sits at a system position, and `f` verified. Refused at the `#define`. C only: in C++ the program's `lie` has C++ linkage and the injected one sits in <stdio.h>'s `extern "C"` block (front-end error #337); macro_channel_contract_own_cxx.cpp is the C++ form
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
int lie(int x) CERASTES_ENSURES(r, r == 1);
#define putchar(c) putchar(c); int lie(int x) { return 0; } extern int putchar(c)  // <- here
#include <stdio.h>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
