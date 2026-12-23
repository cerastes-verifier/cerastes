// expect: rejected cerastes-ambiguous_source_text @ L16
// mode: c23, c++20
// twin: tests/scalar/source_comma_paste_in_argument.c
// Pins: (a) in `assert`'s argument the variadic argument is there but empty: the front end's `F(0, )` is 1 and the `assert` is proved, 2 for gcc and clang and the program aborts
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) part (a) and the implementer's choice for a use in another macro's argument (as built), before any run of this file with the rule: one error at line 16.
#include <assert.h>
#include <cerastes.h>

#define SECOND(a, b, c, ...) c
#define G(...) SECOND(__VA_ARGS__, 2, 1, 0)
#define F(a, ...) G(a, ## __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  assert(F(0, ) == 1);
  return 0;
}
