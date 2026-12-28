// expect: rejected cerastes-unsupported_type @ L13
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_standard_address.cpp
// Pins: record 0011 (8), "an initializer of `auto`": a pointer to a function declared not to return has no type this version reads, and that older rule refuses `auto p = &die` first, so this pin holds with and without (8); when the older rule is lifted (8) has to refuse it.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <cerastes.h>

__attribute__((noreturn)) void die(int);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  auto p = &die;
  return p == nullptr ? 1 : 0;
}
