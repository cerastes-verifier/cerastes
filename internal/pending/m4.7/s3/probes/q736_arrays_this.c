// probe p03r (auditor, question 736): array members of different counts; the other file has a flexible array member
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; int a[2]; } A;
typedef struct { int v; int a[1]; } B;

B* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

A* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static A s;
  return &s;
}

int use(void)
{
  B* a = get();
  a->v = 1;
  A* q = where();
  q->v = 0;
  CERASTES_CHECK(a->v == 1);
  return a->v;
}
