// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: question 2021: a member of a `const` object of static storage whose own list writes a null is read as null. Twin: negative/null_const_member_wrong.c
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

static const struct S written = {0, 1};
static const struct T nested = {{0, 1}, 2};

int reads(void)
    CERASTES_ENSURES(r, r == 2)
{
  int n = 0;
  if (written.p == 0) { n = n + 1; }
  if (nested.in.p == NULL) { n = n + 1; }
  return n;
}

int into_an_object(void)
    CERASTES_ENSURES(r, r == 1)
{
  int* q = written.p;
  return q == 0 ? 1 : 2;
}

int of_a_static_local(void)
    CERASTES_ENSURES(r, r == 1)
{
  static const struct S s = {0, 1};
  return s.p == 0 ? 1 : 2;
}

int of_an_automatic(void)
    CERASTES_ENSURES(r, r == 1)
{
  const struct S s = {0, 1};
  return s.p == 0 ? 1 : 2;
}
