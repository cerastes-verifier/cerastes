// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (8): ordinary comparisons beside the program's own `int err` with <err.h>, `i < err`, `err < 0` and `i > err`, open no template argument list that hides or names a mention.
// Written for Audit X4's finding on record 0011 (8), before instance F's fix was run on it.
#include <err.h>
#include <cerastes.h>

int f(int err)
    CERASTES_REQUIRES(0 <= err && err < 100)
    CERASTES_ENSURES(r, r == err)
{
  int i = 0;
  if (i < err)
  {
    return err;  // <- fails
  }
  if (err < 0)
  {
    return 0;
  }
  if (i > err)
  {
    return 1;
  }
  return err;
}

int main()
{
  return f(0);
}
