// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: an enumeration member compared through a chain of casts to a narrower type says nothing about its value
// Pre-registered from record 0078 item 10, question 1549 and Audit M4; the line and the tag are the build's
#include <cerastes.h>
#include <stddef.h>

enum color { red, green };

struct account {
  const enum color number;
  int balance;
};

// Another unit defines it.
void touch(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (unsigned char)(unsigned)a->number == (unsigned char)(unsigned)cerastes_old(a->number));

int ident(int a)
{
  return a;
}
