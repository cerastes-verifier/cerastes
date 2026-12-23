// Audit F point 5: two structures without a tag, same members; the other file has one type that C calls compatible with both.
#include <cerastes.h>
#include <stddef.h>

typedef struct { int v; } A;
typedef struct { int v; } B;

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
