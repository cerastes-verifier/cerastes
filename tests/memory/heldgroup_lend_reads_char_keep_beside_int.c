// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 668, Audit Q's S4 (q/n2_reads_char_keep_beside_int.c): the function holds `reads` of a `char` cell and of an `int` cell, reads a literal, and lends the `char` cell to a callee that keeps the read share (the function does not promise it back); the int cell gives the block more liveness than the char cell has, so only the value and flag cell terms (and the bounds of the group-range test) keep the kept share out of the literal's
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: verifies in both modes (the baseline ends in an internal check, exit 3)
#include <cerastes.h>
#include <stddef.h>

void keepr(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  (void)p;
}

void f(const char *p, const int *r)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*r))
    CERASTES_ENSURES(cerastes_reads(*r))
{
  (void)"abc"[0];
  (void)r;
  keepr(p);
}

int main(void)
{
  return 0;
}
