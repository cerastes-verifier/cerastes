// expect: verified
// expect: native-ok
// c-only: C++ refuses these forms for another reason (a list that skips a nested struct member)
// Pins: question 2021: a member of a nested struct that the list leaves out as a whole is left out too, and read as null. `main` verifies the three; frozen/dev14 refused them (test-mutator-B3-finding-1.md). Twin: negative/null_const_member_wrong.c
#include <stddef.h>
#include <cerastes.h>

struct S { int* p; int n; };
struct T { struct S in; int m; };

struct U { int m; struct S in; };
static const struct T designated = {.m = 2};
static const struct U trailing = {.m = 2};
static const struct T empty = {};

int reads(void)
    CERASTES_ENSURES(r, r == 3)
{
  int n = 0;
  if (designated.in.p == 0) { n = n + 1; }
  if (trailing.in.p == 0) { n = n + 1; }
  if (empty.in.p == 0) { n = n + 1; }
  return n;
}
