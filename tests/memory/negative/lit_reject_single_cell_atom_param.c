// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/lit_ptr_param_noatom.c
// Pins: a literal for a parameter whose atom covers one cell (cerastes_reads(*p)): the parameter holds a single-cell atom, which a literal block's group cannot match as one object; refused (M8), the caller is not guessed to hold it
// Pre-registered from record 0075 item 10 (question 640: R6, M8) (Part C1), before any run: rejected cerastes-unsupported_expression at the marked line (UNCERTAIN: tag)
#include <cerastes.h>
#include <stddef.h>
int first(const char *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int caller(void)
{
  return first("abc");  // <- here
}
