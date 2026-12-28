// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011, amendment of 2026-12-28, (7): a bare `noexcept`, `noexcept(true)`, `noexcept(false)`, a literal under parentheses and a literal that a macro wrote are accepted, and the type of each is the compilers': the overload over a pointer to the function picks 2 for every one but `noexcept(false)`, 1.  The system headers' own operands (`<utility>`) are not asked.  The twin is negative/noexcept_literal_operand_wrong.cpp.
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
    CERASTES_ENSURES(r, r == 22122)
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
  return ra * 10000 + rb * 1000 + rc * 100 + rd * 10 + re;
}
