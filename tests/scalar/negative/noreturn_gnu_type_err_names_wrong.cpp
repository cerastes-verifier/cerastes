// expect: error postcondition @ L32
// mode: c++20
// twin: tests/scalar/noreturn_gnu_type_err_names.cpp
// Pins: the twin of noreturn_gnu_type_err_names: the claim is false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (8) (question 2042).
#include <err.h>
#include <cerastes.h>

struct Result
{
  int err;
  int value;
};

int local(int x)
    CERASTES_ENSURES(r, r == x)
{
  int err = x;
  return err;
}

int parameter(int err)
    CERASTES_ENSURES(r, r == err)
{
  return err;
}

int member(int x)
    CERASTES_ENSURES(r, r == x)
{
  Result s = {0, x};
  return s.err;  // <- fails
}

int main()
{
  return local(0) + parameter(0) + member(0);
}
