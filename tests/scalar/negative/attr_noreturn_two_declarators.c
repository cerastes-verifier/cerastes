// expect: rejected cerastes-unsupported_attribute @ L8
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment (audit probe): one attribute over two declarators gives one event; it is accepted on `f` (a function) and must be refused for `g` (a function pointer)
// Pre-registered from record 0011 (the amendment of 2026-12-26) and the advisor's read before the code; what stands on `g` is not known: the line, if not the text, may need question 160's correction
#include <cerastes.h>

__attribute__((noreturn)) void f(void), (*g)(void);

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
