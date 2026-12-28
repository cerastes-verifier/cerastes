// expect: verified
// expect: native-ok
// c-only: C++ takes neither a `const` object without an initializer nor, under -Werror, a list that leaves a member out
// Pins: question 2021: a member that the object's list leaves out, or an object with no list, is read as null. Twin: negative/null_const_member_wrong.c
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

static const struct S left_out = {.n = 1};
static const struct S empty = {};
static const struct S no_initializer;
static const struct T inner_empty = {{}, 2};

int reads(void)
    CERASTES_ENSURES(r, r == 4)
{
  int n = 0;
  if (left_out.p == nullptr) { n = n + 1; }
  if (empty.p == 0) { n = n + 1; }
  if (no_initializer.p == 0) { n = n + 1; }
  if (inner_empty.in.p == 0) { n = n + 1; }
  return n;
}
