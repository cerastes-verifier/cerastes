// expect: rejected cerastes-unsupported_annotation @ L10
// c-only: the encoder's depth limit is reached at 198 levels in C++ (64 in C), so the 64-level form is accepted there
// twin: tests/memory/main_args_count.c
// Pins: 0075 item 17 (f), re-read M3 should-fix 1: an OVER-REFUSAL of a pathological depth with an UNTRUE text. An `ensures` of the entry that names only `argc` (64 nested `!` over `(argc == 0) || argc >= 0 || argc < 0`; frozen/m2 accepted it, 63 `!` are accepted by both) is refused at the clause's line with the text "an `ensures` of \"main\" that names `argv`", because the encoder's names_formal answers "names it" once the VIR tree is deeper than 200. Fail closed (a program is refused, never accepted wrongly); the item's third round, so pinned, not fixed. C++ reaches the limit from 198 levels, so this test is c23 only. HOME: the next session that touches the entry's contract checks gives the refusal a true text or removes the limit
// Pre-registered from the re-read M3 auditor's probe (build/m4.6/s7/auditor-m3/t/argc64.c on frozen/m3: unsupported_annotation at the clause), before any run of this file: rejected at the marked line. If a later build removes the limit this test must change with the reason in this header
#include <cerastes.h>
#include <stddef.h>

int main(int argc, char **argv)
    CERASTES_ENSURES(!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!(argc == 0) || argc >= 0 || argc < 0)  // <- here
{
  return argc - argc;
}
