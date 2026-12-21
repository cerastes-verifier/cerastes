// expect: verified
// expect: native-ok
// mode: c23, c++20
//X: the positive form of the five must-fail twins negative/trusted_ptr_cmp_ord_null_<atom>.c (each calls the same declaration with a null pointer held in a variable)
// Pins: 0037 item 12 as amended in M4.6 session 9 (question 663, narrowed after Audit P): the ordering designation rests on the fact that an unguarded `owns`, `reads`, string or range atom in the `requires` cannot be given a null pointer; here each atom kind is called with a non-null pointer and the call is accepted
// Pre-registered before any run: verifies in both modes (the declarations restate their atoms in the `ensures`, so the arrays are returned to the caller)
#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void use_owns(char *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p));
void use_reads(char *p) CERASTES_REQUIRES(cerastes_reads(*p)) CERASTES_ENSURES(cerastes_reads(*p));
void use_string(const char *p) CERASTES_REQUIRES(cerastes_string(p)) CERASTES_ENSURES(cerastes_string(p));
void use_owns_range(char *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p, n) && n >= 0) CERASTES_ENSURES(cerastes_owns_range(p, n));
void use_reads_range(char *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && n >= 0) CERASTES_ENSURES(cerastes_reads_range(p, n));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  char a[1] = {0};
  char b[1] = {0};
  char c[1] = {0};
  char d[1] = {0};
  use_owns(&a[0]);
  use_reads(&b[0]);
  use_string("ab");
  use_owns_range(c, 1);
  use_reads_range(d, 1);
  return 1;
}
