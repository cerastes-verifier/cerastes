// audit B probe: updates in a pure body and on pointers to structures the record leaves out; all should be rejected
#include <cerastes.h>
#include <stddef.h>

struct buf {
  int *q CERASTES_OWNING;
  int n;
};

struct arrs {
  int a[2];
  int k;
};

CERASTES_PURE int pure_step(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n)
{
  p++;
  return *p;
}

CERASTES_PURE int pure_add(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n)
{
  p += 1;
  return *p;
}

void owning_member_struct_step(struct buf *bp)
{
  bp++;
}

void array_member_struct_step(struct arrs *ap)
{
  ap += 1;
}
