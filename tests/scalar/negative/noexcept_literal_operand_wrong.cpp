// expect: error postcondition @ L41
// mode: c++20
// twin: tests/scalar/noexcept_literal_operand.cpp
// Pins: record 0011, amendment of 2026-12-28, (7): the claim that `noexcept(false)` gives a `noexcept` type is false, so the accepted operands really give the compilers' types.
// Pre-registered from record 0011, amendment of 2026-12-28, (7) (question 2155), before edg-backend-B's rule stood.
#include <utility>
#include <cerastes.h>

int pick(int (*)(int))
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pick(int (*)(int) noexcept)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}

#define QUIET noexcept(true)

int a(int) noexcept;
int b(int) noexcept(true);
int c(int) noexcept(false);
int d(int) noexcept((1));
int e(int) QUIET;

int f(void)
    CERASTES_ENSURES(r, r == 22222)
{
  decltype(&a) qa = nullptr;
  decltype(&b) qb = nullptr;
  decltype(&c) qc = nullptr;
  decltype(&d) qd = nullptr;
  decltype(&e) qe = nullptr;
  int ra = pick(qa);
  int rb = pick(qb);
  int rc = pick(qc);
  int rd = pick(qd);
  int re = pick(qe);
  return ra * 10000 + rb * 1000 + rc * 100 + rd * 10 + re;  // <- here
}
