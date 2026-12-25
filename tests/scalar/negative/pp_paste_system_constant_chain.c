// expect: rejected cerastes-ambiguous_source_text @ L14
// expect: rejected cerastes-ambiguous_source_text @ L19
// expect: rejected cerastes-ambiguous_source_text @ L24
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) question 1707: a chain is accepted only where it ends in an accepted shape. Refused: a chain that ends in a list with a sign before the use, a chain that comes back to a name it has passed while a paste is reached (through the definition that `#undef` removed; in the standing definitions the name stays and reads as 0), and a chain that the program's own macro starts (`MINE` for an accepted constant: on the program's line, unlike in a system header's condition, that name is refused). Each condition is true in all three preprocessors (fail closed). A chain of the system header that passes through a macro of the program is not pinned here: it is refused first as `program_macro_in_system_file`
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#define MINE SYSFIX_IMAX

#if SYSFIX_CHAIN_BAD < 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_LOOP_A == 0  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif
#if MINE > 0  // <- here
#define SEEN_C 1
#else
#define SEEN_C 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return SEEN_A + SEEN_B + SEEN_C;
}
