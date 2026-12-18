// expect: rejected cerastes-predicate @ L8
// mode: c23, c++20
// twin: tests/memory/lit_ptr_local_init.c
// Pins: a predicate whose body names a literal: refused (M8); the predicate reader's own tag
// Pre-registered from record 0075 item 9 (M8) (Part C1), before any run: rejected cerastes-predicate at the marked line (UNCERTAIN: tag and line)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PREDICATE bool is_abc(const char *p)  // <- here
{
  return p == "abc";
}

int user(const char *p)
    CERASTES_REQUIRES(cerastes_reads_range(p, 4) && is_abc(p))
{
  (void)p;
  return 0;
}
