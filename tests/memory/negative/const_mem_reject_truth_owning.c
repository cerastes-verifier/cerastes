// expect: rejected cerastes-unsupported_annotation @ L17
// c-only: C++ refuses the owning block first (negative/const_mem_reject_cpp_owning_param.cpp)
// twin: tests/memory/const_mem_contract_says.c
// Pins: the same for an `owning` parameter
// Pre-registered from record 0078 item 10, question 1549 and Audit M3; the failing line is the build's
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

struct account {
  const int number;
  int balance;
};

// Another unit defines it.
void touch(CERASTES_OWNING struct account *a)
    CERASTES_ENSURES(a == NULL || (bool)a->number == (bool)cerastes_old(a->number));

int ident(int a)
{
  return a;
}
