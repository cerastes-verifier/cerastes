// expect: rejected cerastes-string @ L11
// mode: c23, c++20
// twin: tests/memory/str_strlen_index.c
// Pins: 0075 item 3 (A7, tag string, home M8): an atom in a lemma's contract
// Pre-registered from record 0075 item 3 (Part B), before any run: rejected cerastes-string at the marked line
// Pre-run correction (edg-backend-b3 report 1, question 160): A7 fires once per atom, so the ensures atom reported a second line; the ensures holds no atom now and the pin names one line (L11 with the added header line)
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void str_lemma(const char *s)
    CERASTES_REQUIRES(cerastes_string(s))  // <- here
    CERASTES_ENSURES(true)
{
})
