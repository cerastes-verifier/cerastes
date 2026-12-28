// expect: rejected cerastes-config_macro_read @ L24
// mode: c++20
// twin: tests/annotations/config_read_c_wide_overloads.c
// Pins: record 0011's amendment of 2026-12-28, item (5): the auditor's wrong program. The overload of `pick` that the result of `std::wcschr` picks is another one for g++ (`pick(const wchar_t*)`, 2) than for cerastes (`pick(wchar_t*)`, 1).
// Pre-registered from the record and S/auditor-report-w1.md, before edg-backend-B's rule was in the binary.
#include <string>
#include <cerastes.h>
int pick(const wchar_t* q)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int pick(wchar_t* q)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}

// The call stands in a default argument that no call here uses: `cerastes verify` refuses an evaluated call of `wcschr` (no contract), and a `decltype` of one (record 0084 C7), before this row's report.
// So this file itself runs no differently in any build.  With a caller `g()` added, the index `g() - 1` of a one-element array is out of bounds in the g++ 16 build and not in the clang++ 21 build.

const wchar_t* text() { static wchar_t w[2] = {L'a', 0}; return w; }

int g(int x = pick(std::wcschr(text(), L'a')))  // <- here
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[1] = {5};

  return a[g(1) - 1] == 5 ? 1 : 0;
}
