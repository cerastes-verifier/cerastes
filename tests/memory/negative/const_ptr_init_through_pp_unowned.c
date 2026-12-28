// expect: error null-dereference @ L17
// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/const_ptr_init_through_pp.c
// Pins: record 0078 item 11 (b): a function that names no block and has no atom on `**pp` may not read it (the dropped conjunct of `const_ptr_init_through_pp.c`)
// Pre-registered from record 0078 item 11 and audit P's programs, before this file's first run
#include <cerastes.h>
#include <stddef.h>

static const int K[3] = {1, 2, 3};
static const int *gp = K;

static int read_through(const int **pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp))
{
  return **pp;  // <- here
}

int main(void)
{
  return read_through(&gp);
}
