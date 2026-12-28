// expect: rejected cerastes-unsupported_annotation @ L16
// c-only: C++ on the heap stays refused (record 0078 item 10)
// twin: tests/memory/const_mem_contract_owns_block.c
// Pins: the audit's program: `touch` under `owns(*a)` on a `calloc`ed account, whose `const` member the block's owner would keep beside a callee that wrote it (`internal/pending/s15/s5/audit-d/n/`)
// Pre-registered from record 0078 item 10 and question 1549, before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct account {
  const int number;
  int balance;
};

void touch(struct account *a)
    CERASTES_REQUIRES(cerastes_owns(*a))  // <- here
    CERASTES_ENSURES(cerastes_owns(*a));

int main(void)
{
  struct account *a = (struct account *)calloc(1, sizeof *a);
  if (a == NULL) {
    return 0;
  }
  touch(a);
  int k = a->number;
  CERASTES_CHECK(k == 0);
  free(a);
  return k;
}
