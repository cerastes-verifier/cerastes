// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 8 and 19: a `static` function pointer handed out beside a declared-only function with an output of exactly its type: accepted, and a call through the unknown value needs a null test
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop(int x);

unop **lookup(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unop **where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int (*s)(int);
  return &s;
}

int use(void)
{
  int (**p)(int) = where();
  unop **q = lookup();
  if (*p == NULL)
  {
    return *q != NULL;
  }
  return (*p)(1);
}
