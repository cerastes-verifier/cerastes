// expect: error check @ L20
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_field_and_cond.cpp
// Pins: 0074 items 2 and 12: the twin of ../seq_class_lemma_field_and_cond.cpp with one wrong check (`w.size() == 2` for the copy chosen by `?:`, which may have one element): one `check` error at its line
// Pre-registered from record 0074 item 12 and Audit X2 should-fix 1 (session 6), before any run: one error, `check` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_CHECK(w.size() == 2);  // <- here
  CERASTES_CHECK(p->x == p->x);
  if ((t.size() == 1 ? t : u).size() == 1) {
    CERASTES_CHECK(t.size() == 1 || u.size() == 1);
  }
})

int keep(int x)
{
  return x;
}
