// expect: rejected cerastes-preprocessor_state_change @ L11
// expect: rejected cerastes-preprocessor_state_change @ L19
// expect: rejected cerastes-preprocessor_state_change @ L23
// mode: c++20; platform: linux
// twin: tests/annotations/pp_paste_ident_outer_harmless.c
// verify-options: --stdlib=libstdc++
// Pins: record 0074 item 18, the preprocessor channel (Audit G7 finding 1): a lone `'` at a line's end as the left operand of a three-operand paste whose middle argument is empty; the front end lexes the joined text again, so an ordinary string becomes a character literal and live tokens, here libstdc++'s `_GLIBCXX_BEGIN_NAMESPACE_VERSION`. The counterpart of pp_lone_quote_relex.cpp: another compiler refuses the lone quote (no native-ok).
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#include <utility>
#define CAT3(a,b,c) a ## b ## c  // <- here
#define F2(x, e) x ## e )
#define Q EAT(
#define EAT(...)
#define min 1
int f()
    CERASTES_ENSURES(r, r == 1)
{
    CERASTES_GHOST(int g = 0 + F2(CAT3('
, , "' _GLIBCXX_BEGIN_NAMESPACE_VERSION Q \" "), ));
#undef min
#define min 2
    CERASTES_GHOST(int h = 0 + F2(CAT3('
, , "' _GLIBCXX_END_NAMESPACE_VERSION Q \" "), ));
    return min;
}
