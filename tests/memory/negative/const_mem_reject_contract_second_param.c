// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_old.c
// Pins: the read goes through a second parameter under `reads`
// Pre-registered from record 0078 item 10 (Part M), before any run: question 1547
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it.
void peek(struct item *p, const struct item *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_reads(*q) && p->id == cerastes_old(p->id) && q->id == 5);  // <- here

int ident(int a)
{
  return a;
}
