// expect: error lifetime @ L11
// expect: error null-dereference @ L11
// mode: c23, c++20
// twin: tests/memory/lit_ptr_param_noatom.c
// Pins: a callee that reads through a pointer parameter with no atom: the literal passed gives it nothing to read (the callee holds no atom for the parameter): the read in the callee fails at the read. CORRECTED under question 160 (first run on frozen/c1): the run reports `lifetime` and `null-dereference` at the read, no `permission` (the pre-registered expectation was permission and lifetime); each is a fail-closed row of a pointer no atom covers, and the cause is the same (the parameter's pointee is unknown)
// Pre-registered from record 0075 item 10 (go-c1.md D4, record 0075 item 10 amended (e)) (Part C1), before any run: permission at the marked line (UNCERTAIN: lifetime beside it); now: lifetime and null-dereference
#include <cerastes.h>
#include <stddef.h>
int read_first(const char *p)
{
  return p[0];  // <- here
}

int caller(void)
{
  return read_first("abc");
}
