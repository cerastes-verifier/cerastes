// expect: rejected cerastes-unsupported_expression @ L14
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L26
// mode: c23
// twin: tests/memory/ptr_step_local.c
// Pins: 0065 item 6 and item 1 (row 4) (P86 (a) R-a1): vp++ and vp += 1 on a void * and fp++ on a function pointer reach the encoder in C (warning #1143-D only) and are rejected there (unsupported_expression, M8); C only (C++'s front end refuses them, #852)
// Pre-registered from record 0065 item 6, before any run
#include <cerastes.h>

typedef void fn(void);

void *void_inc(void *vp)
{
  vp++;  // <- here
  return vp;
}

void *void_add(void *vp)
{
  vp += 1;  // <- here
  return vp;
}

fn *fn_inc(fn *fp)
{
  fp++;  // <- here
  return fp;
}
