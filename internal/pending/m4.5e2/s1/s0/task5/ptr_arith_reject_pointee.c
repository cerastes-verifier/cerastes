// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23
// twin: tests/memory/ptr_arith_add_array.c
// Pins: 0065 item 1 (row 4) and item 2 ("The pointee is tested"): C23's front end accepts arithmetic and ordering on void * and on a function pointer with warning #1143-D only, so the encoder rejects them (unsupported_expression, M8): vp + 1, vp - wp, vp < wp and fp + 1; C only (C++'s front end refuses them, #852). The joined run decides the exact tag and whether a frontend-warning row is needed
// Pre-registered from record 0065 items 1 and 2 (as filed), before any run: rejected
#include <cerastes.h>

typedef void fn(void);

void *void_add(void *vp)
{
  return vp + 1;  // <- here
}

long void_diff(void *vp, void *wp)
{
  return vp - wp;  // <- here
}

int void_lt(void *vp, void *wp)
{
  return vp < wp;  // <- here
}

fn *fn_add(fn *fp)
{
  return fp + 1;  // <- here
}
