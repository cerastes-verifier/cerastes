# auditor-a report 2 (M4.6 session 11, question 679): build c2b's order of the command-line ambiguity. No path found; one record sentence is now false

Asked: is there a path on which a command-line macro's finding is collected and never reported. Read: `diff -ru c2-src c2b-src` and
c2b-src's `annotation_checks.h`, `diagnostics.cpp`, `encode.cpp` against snapshot A (c2 did not touch them); `pp_scan.*`,
`diagnostics.def`, `selftest.cpp` are byte-identical to c2 [R, cmp]. Probes on `frozen/c2b` with the no-Silicon hook, in
`/tmp/claude-1000/s/860142821605/scratchpad/aa/b21/`. Report 1's B1 to B4 are untouched by c2b (the file scan is unchanged).

## Verify mode: no silent path found
The order [R, source]: `back_end` (`back_end.cpp:20-56`) runs `check_annotations`, whose `check_preprocessor_operators` fills
`g_command_line_ambiguities`; `verify_encode` runs only when nothing was reported; in it the new call
(`encode.cpp:45121-45125`) sits after the two older last gates and before `vir::check_program`, on the only path to the lowering.
Every return before it is taken with at least one error reported: all 101 entries of `diagnostics.def` are errors, so
`reported_count() != 0` means a refusal, and the two older gates return true only after `report_at`. `report_at` cannot drop the new
entry as a duplicate, because nothing was reported when the gate is reached.
Runs on c2b [R]:
| run | outcome |
|---|---|
| `-DX=ê`, a plain function, c23 and c++20 | `ambiguous_source_text`, no position, rc 2 |
| `-DX=ê`, a file with no function | `ambiguous_source_text`, rc 2 (without the `-D`: "nothing to verify") |
| the implementer's `dd.c` shape, and the same with `#undef X` after the use, and with `#undef X` + `#define X 1` | `ambiguous_source_text`, rc 2: the finding survives the macro's undefinition |
| `-DX=ê '-DY=1 #'` | two errors |
| `-DX=ê` with a configuration-macro read (`__GNUC__`) | `config_macro_read` alone, rc 2 |
| `-DX=ê` with an encoder error, with a check error (`__COUNTER__`) | that error alone, rc 2 |
| `-DX=ê -UX` | the driver refuses `-U` |
Not determined: a self-test hook other than `silicon_timeout` (`abort` and `internal_error` end as tool failures before the gate, by
reading); `g_command_line_ambiguities` is never cleared, which matters only if `check_annotations` ran twice in one process ([I] it
does not).

## Should fix: `cerastes-fe` is now silent, and the record says otherwise
[R] `frozen/c2b/cerastes-fe --c23 -DX=ê plain.c`: no diagnostic, rc 0 (c2: the error, rc 2); the same for a carriage return in a
`-D` value. No verdict depends on it (the `rejected ... @ none` tests are verify tests). But decision 0074 item 18 still says "Both
modes (`cerastes verify` and `cerastes-fe`) report it" (working tree, line 716) and "A macro's replacement text (of the command line,
...) ... refused ... with no position": narrow that sentence to verify mode for a macro of the command line, as
`annotation_checks.h`'s new comment already does. A system file's macro is still reported in both modes.

## Note
The excerpt change (`diagnostics.cpp:141-142`) [R]: a file with a null character in a comment is refused with
`ambiguous_source_text` and the excerpt prints a blank in its place.
