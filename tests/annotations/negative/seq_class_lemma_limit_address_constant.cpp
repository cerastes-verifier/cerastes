// expect: rejected cerastes-ghost @ L16
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_lemma_field_and_cond.cpp
// Pins a LISTED LIMIT of record 0074 item 12 (f) (Audit X2 round 3, should-fix 1): an address constant (`&garr[1]`, the address of a global array's element) in a lemma's code, beside a class variable the front end flags (`S w = t;` makes the parameter `t` address-taken in the IL), is refused with `cerastes-ghost`, 'an expression of a kind this version does not read in a lemma whose parameter ... the front end flags as address-taken'; the same comparison with the int or the C spelling's sequence is read (home M8: extending the reader's walk to address constants)
// Pre-registered from record 0074 (Part X) and the audit's w48c_addr_const_code.cpp, before any run: one rejection `cerastes-ghost` at the `if`'s line, as frozen/x6 prints it. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

typedef cerastes::seq<int> S;
int garr[3];

CERASTES_LEMMA(void lemk(S t, int* p)
    CERASTES_REQUIRES(t.size() < 100)
{
  S w = t; if (p == &garr[1]) { CERASTES_CHECK(w == t); }  // <- a
})

int keep(int x)
{
  return x;
}
