// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 11 (question 343, Part X): &p[0] under owns_range(p, n) with 1 <= n, and &p[i] with 0 <= i < n, passed to a callee that has no atom on its parameter and returned: the explicit permission row (the structure pointer is well-formed, WF_S) holds, as Silicon's own check of the callee's requires always held
// Pre-registered from record 0065 item 11 (Part X), before any run: verifies (record 0064 item 7: inside the range everything verifies)
#include <cerastes.h>

struct P {
  int x;
  int y;
};

void sink(struct P *)
{
  (void)0;
}

void pass_first(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(&p[0]);
}

struct P *first(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  return &p[0];
}

void pass_at(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  (void)n;
  sink(&p[i]);
}

struct P *at(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  (void)n;
  return &p[i];
}
