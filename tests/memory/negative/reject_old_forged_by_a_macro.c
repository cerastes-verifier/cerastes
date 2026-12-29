// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L18
// c-only: `__typeof__` keeps a qualifier in C only
// twin: tests/memory/sizeof_operand_old_const.c
// Pins: record 0084 C7 (re-read T2: T2-2): the typeref that `cerastes_old` writes is passed over only where the cast's type is the unnamed pointer that the macro writes: one macro's text used twice has one written position, so a program's typedef written
// by the same macro as the cast's operand is refused, by a function-like macro or by an object-like one
#include <cerastes.h>

const int* gp;

#define FN(e) \
  typedef __typeof__(e) *Forged; \
  int same(void) CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(e)) \
     CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(e) && r == *(Forged)cerastes_old_(&(e))) { return e; }
FN(*gp)  // <- here

#define E *gp
typedef __typeof__(E) *Named;  // <- here
int other(void) CERASTES_REQUIRES(cerastes_reads(gp) && cerastes_reads(E))
     CERASTES_ENSURES(r, cerastes_reads(gp) && cerastes_reads(E) && r == *(Named)cerastes_old_(&(E))) { return E; }

int of_a_function_like_macro(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(*(Forged)0) x = 5;
  *(int*)&x = 6;
  return x;
}

int of_an_object_like_macro(void)
    CERASTES_ENSURES(r, r == 6)
{
  __typeof__(*(Named)0) x = 5;
  *(int*)&x = 6;
  return x;
}
