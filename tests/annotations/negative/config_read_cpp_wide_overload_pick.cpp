// expect: rejected cerastes-config_macro_read @ L24
// mode: c++20
// twin: tests/annotations/config_read_c_wide_overloads.c
// Pins: record 0011's amendment of 2026-12-28, item (5): the auditor's wrong program. The overload that `decltype` picks is another one for g++ (`pick(const wchar_t*)`, 2) than for cerastes (`pick(wchar_t*)`, 1), and the index `pick(q) - 1` of a one-element array is out of bounds in the g++ build.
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

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[1] = {5};

  decltype(std::wcschr((const wchar_t*)nullptr, L'a')) q = nullptr;  // <- here
  return a[pick(q) - 1] == 5 ? 1 : 0;
}
