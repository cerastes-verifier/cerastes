// expect: rejected cerastes-unsupported_annotation @ L10
// mode: c23, c++20
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (re-read M2 should-fix 2; home M8): an `ensures` of the entry that names `argv` under 99 `!` (past the encoder's old depth limit of its own scan, which answered "does not name it") is refused by the encoder at the clause's line with the `ensures` text, not by the checker's backstop at the declaration with the parameter text
// Pre-registered before any run on frozen/m3: rejected cerastes-unsupported_annotation at the marked line (the tag and text of main_args_reject_ensures_argv.c; shallow forms of 60 and 150 levels were probed too). Probed on frozen/m2 (the file's fixture d3_deep99.c): the backstop printed unsupported_expression at L9 (the declaration), so the c23 run of this test FAILS on frozen/m2 and passes only on frozen/m3; the c++20 run passes on both (probed: the C++ form already reaches the encoder's refusal at 60, 99 and 150 levels) (edg-backend-m3's fix of re-read M2 should-fix 2)
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
    CERASTES_ENSURES(!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!(argv == NULL) || argc >= 0 || argc < 0)  // <- here
{
  return argc - argc;
}
