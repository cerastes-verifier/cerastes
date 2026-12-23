// expect: error check @ L16
// mode: c23, c++20
// timeout: 900
// twin: tests/memory/heldgroup_lend_strcpy_into_range_param.c
// Pins: a check that the third byte is 'd' after copying "abc": one check error
// Pre-registered from record 0075 item 9 (Amended in session 9, question 668) and design-668 section 7, before any run of the fix's binary: check at the marked line, no internal check. Moved to tests/long/ in M4.6 session 11 (record 0057, question 681(a): timed out at the 300 s limit in a full check on the x86-64 box under load, C++20; 35 s for both modes alone on the workstation; the added timeout line moved the code down, so the blank line after the includes was removed and the expect line stays). The byte is read into a local first (M4.6 session 11; a `const` local, since a plain one draws a set-but-unused warning in C++20): with `m[2] == 'd'` inside the check, z3's search in the C++20 mode was unstable (not finished in 900 s on a loaded workstation; held to three CPUs, 3 of 15 runs did not finish in 60 s and the others took 11 to 21 s; the Viper of the old and the new path is byte-identical), while with the local every run finished (C++20 15 of 15, 12 of them on three CPUs, C23 6 of 6, 9 to 19 s)
#include <string.h>
#include <cerastes.h>
#include <stddef.h>
void f(char *m, int n)
    CERASTES_REQUIRES(4 <= n && cerastes_owns_range(m, n))
    CERASTES_ENSURES(cerastes_owns_range(m, n))
{
  (void)n;
  strcpy(m, "abc");
  const char c = m[2]; (void)c; CERASTES_CHECK(c == 'd');  // <- here
}

int main(void)
{
  return 0;
}
