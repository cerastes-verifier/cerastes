// expect: rejected spec_only_not_alone @ L19
// expect: rejected spec_only_not_alone @ L20
// expect: rejected spec_only_not_alone @ L21
// expect: rejected spec_only_not_alone @ L22
// expect: rejected spec_only_not_alone @ L23
// expect: rejected spec_only_not_alone @ L24
// expect: rejected spec_only_not_alone @ L25
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: record 0074 item 13 (owed by the pin move 16): each prefix or suffix on a hand-written lemma, behind a hand-written anchor, is the front end's error: the attribute-declaration does not stand alone. `extern "C"` and a lone `[[deprecated]]` or `__extension__` also stand in lemma_reject_unanchored_hand_assert_*. Microsoft's `__declspec` is another error in this mode
#include <cerastes.h>

#ifdef __cplusplus
static_assert(true, "cerastes lemma");
#else
static_assert(1, "cerastes lemma");
#endif

[[deprecated, cerastes::ghost(void same_list(int n) [[cerastes::requires(0 <= n)]] {})]];  // <- same_list
__attribute__((unused)) [[cerastes::ghost(void gnu_before(int n) [[cerastes::requires(0 <= n)]] {})]];  // <- gnu_before
[[cerastes::ghost(void gnu_behind(int n) [[cerastes::requires(0 <= n)]] {})]] __attribute__((unused));  // <- gnu_behind
[[cerastes::ghost(void list_behind(int n) [[cerastes::requires(0 <= n)]] {})]] [[deprecated]];  // <- list_behind
__extension__ [[cerastes::ghost(void extension(int n) [[cerastes::requires(0 <= n)]] {})]];  // <- extension
alignas(8) [[cerastes::ghost(void alignment(int n) [[cerastes::requires(0 <= n)]] {})]];  // <- alignment
[[deprecated]] [[cerastes::ghost(void list_before(int n) [[cerastes::requires(0 <= n)]] {})]];  // <- list_before

int keep(int x)
{
  return x;
}
