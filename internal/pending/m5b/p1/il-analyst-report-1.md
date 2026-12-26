# il-analyst, report 1: tables T-G, T-P, T-B (2026-12-26, 14:37Z to 15:00Z)

Builds: `$S/edg-backend-e/bin/{pin,tip}-*` (pin `c8a18a5c47`, tip `9a224d16f2`, lane sources `6be6ba957d`). `D` = `$S/il-analyst`. `F` = `.claude/worktrees/m5b-fork/src`.
[R] = run or read in this session; [I] = inferred. `counsel`: 0 calls. One real Silicon run; all other `verify` runs with `CERASTES_PROBE_NOSILICON=1`
(there, "Silicon did not produce a verdict" means every front-end and encoder check passed; it is not a "verified").

## Outcome

| Table | Plan's "Expected" | Answer |
|---|---|---|
| T-G | no form of `GCC diagnostic` changes a severity | **Holds: none does** |
| T-P | carrier (i) shows every live pragma once with its line; no macro expansion | **Fails for (i): four live forms are dropped.** No expansion holds |
| T-B | a typeref the encoder can refuse | **A typeref exists but is not enough: take the "else" (identifiers).** 1042's premise is partly false |

## Decisions needed

1. **Carrier of rule G** (G3 and T-P name (i), else (ii) with the owner told). (i) is out. Options:
   - (ii) the text scan (`pp_scan.cpp`): sees `%:`, comments, splices and directive lines inside macro arguments [I from code, pp_scan.cpp:879-899; not run]; refuses pragmas of skipped groups too (`#ifdef _MSC_VER` blocks).
   - (iv), new, not in the plan: run the annotated reading with EDG's `--list FILE`. The raw listing holds every source line of every file, marked `N` (live), `S` (skipped), `X` (expansion), with `L` file markers. Every dropped form is in it, and skipped lines are marked exactly [R, below]. Use: pragmas found by the scan of (ii), minus those the listing marks `S` in every occurrence.
   - **I would take (iv) with (ii)'s scan**: fail closed, no over-refusal of skipped groups. If that is more than the session wants, (ii) alone, and the owner told.
2. **`mark` in G1 has no effect.** A live `#pragma mark` is EDG's #161, an error under `--diag_error=161`, at pin and tip [R `D/tp/probes/p01_plain.c`: `line 1: error #161-D: unrecognized #pragma`]; G2 keeps EDG's report. Either drop `mark` from G1 (nothing changes for a user), or accepting it needs more than the list (a rule change). The only test holding a live-form `mark` has it in a skipped group or expects refusal (`tests/scalar/source_warning_comment_closed.c`, `negative/source_pragma_mark_line_comment.c`).
3. **1042, the builtins.** The old pin already takes many positions, and one such program is **verified** there; refusal "by name" newly refuses them. No file under `tests/` or `doc/.../examples` names one [R grep]. **I would refuse all of them by identifier in verified files** (fail closed) and say so to the owner; a refusal of only the newly accepted forms needs position logic and I see no reason for it.

## T-G: no

- Code [R]: `gcc_pragma` (F/preproc.c:4332) -> `process_gnu_diagnostic_pragma` (F/preproc.c:4290-4329) only reads tokens and sets `gcc_pk_diagnostic`. The only severity setters reached from pragmas are `diag_pragma` and `diagnostic_pragma` (F/error.c:8280-8342), EDG's own `diag_*`/`diagnostic`.
- Probes [R] `D/tg/gen.py`, `run.py`, `tip.txt`: one program per number (1901, 161, 1675, 1665, 1422, 1654, 26, 3255, 42, 144 C and C++, 167 C and C++, 513, 1162, 1828, 138 (two), 175, pp_value_wraps = #3657 at tip, #3634 at pin), each under `ignored "-W<natural>"`, `ignored "-Weverything"`, `push`+`warning`, `_Pragma`. **27 cases, no variant differs from its control at tip.** At pin the variants only add #1675.
- `#pragma clang diagnostic ...` (any form): #161, refused [R `form_clangdiag`]. `_Pragma`: cerastes's `preprocessor_state_change` [R `138.op.c`].
- Ill-formed `GCC diagnostic` lines at tip [R `form_*`]: #1675 (refused): bare, unknown kind, `diagnosticpush`, `ignored_attributes`. Warning #1038 only, **accepted**: no string, `L"..."`, a bare identifier, parentheses, a macro as the string. **Silently accepted**: `"a" "b"`, `""`, `fatal`, `push junk`, `"x" junk`, `#define push pop`. So G1's list must check the whole line itself (`push` or `pop` alone; one narrow literal and nothing after).

## T-P

### Carrier (i): NO
Probes [R] `D/tp/gen.py`, `run.py` (runs `--cerastes_preprocess annotated` with verify's arguments and applies `tokenize`'s `#` rule); outputs `D/tp/out/{tip,pin}/`, `tip.txt`, `pin.txt`. **Pin and tip print the same.**

**Dropped, though live for EDG and honoured by gcc 16 and g++ 16:**

| Form | pp output | Probe |
|---|---|---|
| `%:pragma GCC ivdep` | the line starts with `%:`, not `#` | p05, live/l2 |
| `#pragma /*\n*/ GCC ivdep`, `#pragma GCC /*\n*/ ivdep`, `#/*\n*/pragma ...` | the first line is not printed; the rest is ordinary tokens | p07, p27, live/l3, l4 |
| a pragma inside a macro's arguments (used or unused parameter) | nothing at all | p08, p28, live/l6 |
| `#include` inside a macro's arguments | the header's pragmas are not printed (gcc rejects my native case) | p25 |

- Native [R] `D/tp/live/l0..l6`, `-O2`, `a == b+1`: without pragma 63; l1, l2, l3, l4, l5 (NUL), l6, l8 (lone CR), l9 (CRLF) print 4 (gcc-16 and g++-16). Clang 21 refuses a pragma inside macro arguments.
- EDG at tip [R `tip-fe --il_display` on l2, l3, l4, l6]: an IL pragma entry `"GCC ivdep"` (`pk_gcc_next_statement`, F/il_def.h:6747).
- cerastes, tip without new code [R `D/tp/live/v2, v3, v4, v6`, NOSILICON]: all reach Silicon. At pin all are #1675 [R]. **So carrier (i) would open wrong verifications with the move.**
- Causes [R]: preproc.c:3385-3474 (`pass_to_output` is set after `look_up_pragma_id` has consumed a comment with its newline; in the preprocess-only branch 3410-3445 only `once` forces the first line); tokenize's `c == '#'` (two_readings.cpp).

**Also not printed** [R p11]: `push_macro`, `pop_macro` (F/preproc.c:3422-3427) and `GCC system_header` (3443-3445). The first two are accepted and their operand is checked by `pp_scan` (`pragma_arguments`); the third has its own refusal. No harm.

**Shown, once, with its line** [R p01-p04, p06, p11, p12, p16-p18, p20, p22, p23]: plain; `# pragma`; comments on one line (kept verbatim: **the matcher must treat comments, `\t`, `\f`, `\v` as blanks**); a splice anywhere; own header; last line without newline; CRLF; BOM; `once`, `mark`, `pack`, `weak`, `ident`, `#ident`, `diag_*`, `diagnostic`, `STDC`, `omp`, unknown ones, an empty `#pragma`. Skipped groups: not printed (p13).

**Other questions** [R]:
- `#line` and `# n "file" 3` change the names in the output (p02, p02c), but any of them in a verified file is refused (`line_directive_in_verify`, live/v11, v12, v14).
- Two readings that differ in a pragma: refused, `annotation_changes_program` (p14, `CERASTES_PROBE_READINGS=1`).
- `_Pragma`: stays tokens, never a `#` line (p09); refused by 1038.
- Trigraphs: off in EDG (#1406, p10) and in gcc 16 / clang 21 with `-std=c23`, `-std=c++20`.
- NUL and lone CR: refused today by `pp_scan` (`ambiguous_source_text`; live/v10, l5).
- **When is the readings code skipped? Never for a run that can say "verified":** `verify_command` starts it before `edg_main` (verify_main.cpp, `readings.start`, ~l.790 of the pin's tree) and compares after every successful front end and before Silicon (`readings.finish()`). Only `cerastes-fe` (walk, il_display; no verdict) has none.

### Carrier (iv): the raw listing [R `D/tp/probes/list/*.lst`, `--cerastes_preprocess annotated ... -E --list F`]
- p07, p08, p27, p28, p05, p25, p11: every pragma line is there, raw, marked `N` (push_macro, pop_macro, system_header too).
- p13, p29, p30: lines of skipped groups are `S`; a header included twice shows `S` the first time and `N` the second (**live if `N` in any occurrence**). `#if 0` / `#endif` lines themselves are `N`; text after a skipped line splice can repeat as `X` (p29 l.35): use `N`/`S` lines only.
- Code: F/lexical.c:6606-6689, 9847: a line is `S` only when the front end is in a skip both when it reads and when it writes it.
- A directive can span several listed lines (comment, splice): the reader must join them (the scan's job). Not designed or measured: size and time with system headers.

### Word expansion: none [R `D/expand/`]
- gcc-16, g++-16, clang-21, clang++-21: with `GCC`, `diagnostic`, `ignored`, `warning`, `error`, `push`, `pop`, `once`, `mark`, `push_macro`, `pop_macro` defined as other words, each pragma behaves as written (diag3.c equals its control; once.c, pm.c, mark.c).
- Operands: the `GCC diagnostic` string is not expanded (gcc "missing option", clang "expected string literal"). `push_macro(N)`: **clang expands `N`, gcc errors** (pm2.c); G1 requires the literal, so refused.
- EDG: `expand_macros` FALSE for the `GCC` kinds (F/pragma.c:1888-1940) and, outside Microsoft mode, for the pragma name (F/preproc.c proc_pragma).

### For G's list: what EDG accepts in silence at tip [R p11, both languages]
`once`, `push_macro`, `pop_macro`, `pack`, `weak`, `ident`, `diag_suppress`, `diag_default`, `diagnostic`, `GCC diagnostic`, `GCC target`, `push_options`, `pop_options`, `visibility`, `STDC FP_CONTRACT`, `STDC FENV_ACCESS`, `redefine_extname`; `ivdep`/`unroll`/`novector` (silent before a loop, warning #607 elsewhere). #161: `mark`, `omp`, `message`, `clang ...`, unknown. #1675: `GCC optimize`, `GCC poison`.

## T-B

### Names [R]
`F/symbol_tbl.c` `type_transform_names` (ends l.20010), 16: `__add_lvalue_reference`, `__add_pointer`, `__add_rvalue_reference`, `__decay`, `__make_signed`, `__make_unsigned`, `__remove_all_extents`, `__remove_const`, `__remove_cv`, `__remove_cvref`, `__remove_extent`, `__remove_pointer`, `__remove_reference`, `__remove_reference_t`, `__remove_restrict`, `__remove_volatile`. `__underlying_type` is a keyword of its own, accepted everywhere at pin already: not part of the change. **C: refused by EDG** (#1543 "not allowed in current mode", or parse errors), both builds [R `D/tb/probes/*.c`].

### Old pin against tip [R `D/tb/tip.txt`, `pin.txt`; C++20, `__remove_pointer`]
- **Accepted at pin already:** global (all 16 names), typedef, alias, member, return type, trailing return, friend's return, parameter other than the first, `static` local, `static_cast` (in a contract too), `new`, `check`.
- **New at tip:** local at the start of a statement, first parameter, `sizeof`, `alignof`, functional cast, C cast, `decltype(...)` of it, braced functional cast, array, pointer declarator, nested, condition, `for` init; `sizeof` in a contract.
- cerastes passes global, typedef, param, return type, `static_cast`, static local at pin and tip [R NOSILICON `v_*.cpp`]; **`D/tb/probes/v_all.cpp` at the pin, real run: `verified (2 functions; ...)`** (typedef, global, second parameter, static local, static_cast, `std::remove_pointer_t`).

### What the IL keeps [R gdb on the frozen `cerastes-fe` at `back_end()`, `D/tb/dump.py`, `gdbrun.sh`]
(`--il_display` is no evidence here: it prints a reference to this typeref as `int` and does not dump the entry.)
- A `tk_typeref` with `typeref.kind` = `trk_<name>` (F/il_def.h:9754-9768), `typeref.type` = the result, `extra_info->operator_type_arg` = the argument (il_def.h:9506). **No position** (`decl_position.seq` 0).
- Kept on: local, `for` and condition variables, global, `static`, field, typedef (`typeref(none)` -> `typeref(remove_pointer)`), parameter `declared_type` and `type`, return type, array element, cast and `new` expression types, `sizeof`/`alignof`'s type operand.
- Kept **only in a folded constant's backing expression** (`constant->expr`): `return __remove_pointer(int*)(3);`, `sizeof`/`alignof` results, contract constants.
- **Kept nowhere:** global array bound `int a[sizeof(__remove_pointer(int*))]`, `static_assert`, `case` label, `__remove_pointer(int*){4}`.
- **Same kinds from the standard library:** `std::remove_pointer_t<int*> x` is `typeref(is_template_alias) typeref(is_template_alias) typeref(remove_pointer) int`, at pin and tip [R `std_trait.cpp`].
- So a refusal by typeref kind misses positions and newly refuses `<type_traits>` in verified code. **Refuse by identifier** (`pp_identifiers` over verified files, the 16 names).

## Not run
(ii)'s scan on the dropped forms; (iv) as cerastes code, its cost with system headers; `#embed`/PCH; Microsoft mode.
