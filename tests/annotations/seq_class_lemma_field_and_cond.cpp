// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 2 and 12 (Audit X2 should-fix 1): a lemma over a struct pointer and two class parameters: a field read (`p->x`) in a `check`, and `t.size() == 1 ? t : u` as the source of a copy (`w = ...`) and as the object of a member call (`(...).size()` in an `if`); each is a class value beside a field access or a `?:` over class variables, which the reader must accept in a lemma
// Pre-registered from record 0074 item 12 and Audit X2 should-fix 1 (session 6), before any run: verifies (twin: negative/seq_class_lemma_field_and_cond_wrong.cpp). The frozen/x5 binary refuses it (the audit's c4_field_check, b01_cond_init, a13b_cond_obj shapes); the fix is pending. UNSURE: `cerastes_owns(*p)` for a lemma's struct pointer parameter, `?:` arms of one class type as a member-call object. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  struct P* next;
};

CERASTES_LEMMA(void pick(cerastes::seq<int> t, cerastes::seq<int> u, struct P* p)
    CERASTES_REQUIRES(1 <= t.size() && t.size() < 100 && u.size() < 100 && cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  cerastes::seq<int> w = t.size() == 1 ? t : u;
  CERASTES_CHECK(w.size() == t.size() || w.size() == u.size());
  CERASTES_CHECK(p->x == p->x);
  if ((t.size() == 1 ? t : u).size() == 1) {
    CERASTES_CHECK(t.size() == 1 || u.size() == 1);
  }
})

int keep(int x)
{
  return x;
}
