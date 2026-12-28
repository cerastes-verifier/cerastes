// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: the same in a contract type
// Pre-registered from record 0078 item 10, question 1549 and Audit M3; the failing line is the build's
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

struct account {
  const int number;
  int balance;
};

typedef void change_fn(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (bool)a->number == (bool)cerastes_old(a->number));

void use(change_fn *f, struct account *a)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a))
{
  f(a);
}

int ident(int a)
{
  return a;
}
