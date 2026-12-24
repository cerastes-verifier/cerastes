// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23, c++20
// twin: tests/memory/static_local_ext_reads_no_output.c
// Pins: record 0076 item 19: a `reads` output of another type refuses the handed-out local
// Pre-registered from record 0076 item 19 before Part S's code (session 6); an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

const long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_reads(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  const long* p = get();
  int* q = where();
  *q = 1;
  return *p > 0;
}
