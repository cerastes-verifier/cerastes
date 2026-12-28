// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8): <err.h> declares `err` noreturn; the program's own `err` as a local, a member and a parameter is no mention of it.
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
  Result s = {x, 0};
  return s.err;  // <- fails
}

int main()
{
  return local(0) + parameter(0) + member(0);
}
