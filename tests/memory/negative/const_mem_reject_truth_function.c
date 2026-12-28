// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: a clause that restates only the truth value of a `const` member says nothing about its value (a function without a body)
// Pre-registered from record 0078 item 10, question 1549 and Audit M3; the failing line is the build's
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

struct account {
  const int number;
  int balance;
};

// Another unit defines it.
void touch(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (bool)a->number == (bool)cerastes_old(a->number));

int ident(int a)
{
  return a;
}
