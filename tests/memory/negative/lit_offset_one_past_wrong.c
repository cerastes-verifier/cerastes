// expect: error postcondition @ L11
// mode: c23, c++20
// twin: tests/memory/lit_offset_one_past.c
// Pins: the same program with the result claimed to be 1 (the one-past-the-end pointer is not null, so the comparison gives 0): postcondition at the return
// Pre-registered from record 0075 items 8 and 10 (the session 6 follow-up to step 4 of test-mutator-s6), before any run: postcondition at the marked line. Line corrected from L10 to L11 before the first harness run (a miscount of the header lines; the probe put the error at the return, line 11: question 160)
#include <cerastes.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
  const char *p = &"abc"[4];
  return p == 0;  // <- here
}
