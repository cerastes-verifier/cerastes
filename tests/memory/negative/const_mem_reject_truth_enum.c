// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: an enumeration member compared through a cast to a narrower type says nothing about its value
// Pre-registered from record 0078 item 10, question 1549 and Audit M3; the failing line is the build's
#include <cerastes.h>
#include <stddef.h>

enum level { LOW, HIGH };

struct account {
  const enum level level;
  int balance;
};

// Another unit defines it.
void touch(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (char)a->level == (char)cerastes_old(a->level));

int ident(int a)
{
  return a;
}
