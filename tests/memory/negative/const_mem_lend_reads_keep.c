// expect: error lifetime @ L22
// mode: c23, c++20
// twin: tests/memory/const_mem_lend_reads.c
// Pins: a callee keeps a share of the structure: the exit states the const share of the member and fails
// Pre-registered from record 0078 item 10 (Part M), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  const int id;
  int count;
};

// Another unit defines it: it keeps the share it is given.
void keep(const struct item *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int main(void)
{
  struct item a = {1, 2};
  keep(&a);
  return 0;  // <- here
}
