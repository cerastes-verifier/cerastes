# il-analyst-h2 report 1 (M4.6 session 6, Part H, VIR side)

**Outcome: done, no STOP.** The prototype patch applied cleanly to the C2 worktree, was re-read hunk by hunk, and the VIR side builds (0 warnings) and self-tests with 0 problems. Seven D-H2 cases were added. All claims [R] unless marked [I].
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = $W/build/m4.6/s6.

## What I changed (src/vir, src/viper only)
- `patch -p1 < $S/il-analyst-h/part-h-vir.patch` (dry run first, then applied; src tree matched `refs/tmp/m4.6-s5-c2park` before: `git diff --stat refs/tmp/m4.6-s5-c2park -- src` was empty). Files: `src/vir/{vir.h,vir.cpp,check.cpp,lower.cpp}`, `src/viper/{selftest.cpp,selftest_cases46.inc}`, new `src/viper/selftest_cases70.inc` (**untracked: the commit needs `git add`**).
- Re-check against the worktree: every hunk read (vir.h `zero_line`, `StrRoot::HeapBlock`, `Type::view_name()`; vir.cpp `counted_block_atom(.., zero_line)`; check.cpp element rule 8 bits, result-marker rule, `zero_line`-only-on-counted-owns_block, the `HeapBlock` root case; lower.cpp zero row in `block_conj`, `Plain` mode guard for a zero-line atom, `end = len(block_of(t))` placed before the `Array` branch in `str_block`'s chain, `view_name()` in the free view's text). The `StrRoot` switches elsewhere: check.cpp only (`string_call_rules`), lower.cpp's chain; encode.cpp sets the other kinds (grep of `StrRoot::` in src). No C2 line was changed or reformatted.
- One formatting fix forced by `scripts/format.sh --check`: in `Builder::counted_block_atom` (vir.cpp) the trailing comments `e->b = count; // ...` (an existing H1 line) and my `zero_line` line are now comments on their own lines (the rule: no comment on a code line; the formatter wanted to align it). Behaviour-neutral.
- **D-H2:** the VIR needs no change for a literal count: the counted view is called with a constant (`call(view, {K})`) exactly as with a variable [R: `hcconst_*` Viper `t__0 := f_calloc__0(16)`]. Seven new lowering cases in `selftest_cases70.inc` (end of `define_hc_cases`): `hcconst_malloc_16` (verifies), `hcconst_malloc_16_at_k` (p[16]: out-of-bounds), `hcconst_calloc_16_zero_last` (reads the zero line at p[15], verifies), `hcconst_calloc_16_nonzero` (check(p[3]==1): check), `hcconst_calloc_16_leak` (leak), `hcconst_malloc_2` (smallest K, verifies), `hcconst_malloc_2_at_k` (p[2]: out-of-bounds).
- **F4 flip** (pre-approved by go-h): `h1a_check_char_element` (`unsigned char`) is now `lc`, plus `h1a_check_signed_char_element` (`selftest_cases46.inc:126-138`). No other `h1a_*` text changed.

## Evidence
- Build: `flock build/m4.6/build.lock cmake --build build/cmake -j 6 --target cerastes-vir-selftest`, no error or warning lines (only ninja's "premature end of file; recovering" notice). Binary sha256 c931731b02ccd24e1dbf650420fb63068d924c39d7a2caf0f85c4952354e565e. **I did not build `cerastes` or `cerastes-fe`**: `src/backend/encode.cpp` is edg-backend-h2's and in flux; the interface they need from me is in the table below.
- Self-test: `./build/cerastes-vir-selftest $S/il-analyst-h2/st3` -> "4626 lowering cases written, 1281 rejection cases checked, 0 problems" (4588 + 29 + 2 + 7 lowering; 1276 - 1 + 6 rejection).
- **Existing programs unchanged:** `diff -rq $S/c2/st $S/il-analyst-h2/st3` lists 76 lines, **every one "Only in ...st3" (38 cases x .vpr/.map = the 29 hc*, 2 h1a_check_*char*, 7 hcconst_*); no "differ" line** (the old `h1a_check_char_element` was a rejection case: no file). The 4588 C2 outputs (.vpr and .map) are byte-identical. st3 also equals the prototype's `new_out2` for the 31 earlier new cases (diff of st vs il-analyst-h/proto/new_out2: empty).
- Silicon (one run at a time, `$S/il-analyst-h/runsil.sh`, 4 provers, `$S/il-analyst-h2/silicon-hcconst.txt`): `hcconst_malloc_16`, `_calloc_16_zero_last`, `_malloc_2` verify (6.7 to 8.1 s). Each twin fails once, at the line the self-test map names: `_calloc_16_leak` L69 `leak`, `_calloc_16_nonzero` L67 `check`, `_malloc_16_at_k` L65 and `_malloc_2_at_k` L65 `out-of-bounds` ("writes `p[16]`/`p[2]` outside the object") [R: `grep` of `*.vpr.map`]. The earlier 31 cases' Silicon verdicts are il-analyst-h's (`il-analyst-h/silicon-all.txt`), not re-run here: their Viper is byte-identical to the prototype's [R: diff], so the verdicts carry over [I].
- `scripts/format.sh --check`: only `src/backend/encode.cpp` differs (edg-backend-h2's file, in progress); all my files conform.
- Processes: none left (no java/z3 of mine). Mishap, cleaned: I ran `cerastes-vir-selftest --help`, which took `--help` as the output directory and wrote 9,238 files into `$W/--help`; removed (`rm -rf -- ./--help`; `git status` shows nothing stray).

## Interface for edg-backend-h2 (all in vir.h, unchanged from part-h-vir.md section 1)
| Need | API |
|---|---|
| counted view with calloc's zero line | `Builder::counted_block_atom(ptr, count, loc, /*zero_line=*/true)`; the view's `result_init` must be `None` (checker refuses `RefToUninit` with a zero line) and `allocator = Platform`; malloc's view stays `RefToUninit`, `zero_line` false |
| string root over a heap block | `StrArg{param, StrRoot::HeapBlock, root}`, `root` = the `Call` node of the counted view |
| element name in reason texts | `Type::view_name()` ("signed char"/"unsigned char" for any 8-bit non-enum integer) |
| element types | checker accepts 8/16/32/64-bit non-enum integers; `bool`/enum/char8_t cannot be told apart in VIR from `unsigned char`/refused: the encoder's C-type refusal is the rule |

## For the orchestrator / lint owner
- The F4 flip is the only self-test verdict change (pre-approved). Nothing else needs a decision.
- Lint rows owed (unchanged from part-h-vir.md section 7): `schar`/`uchar` in `ARRAY_VIEW_SUFFIXES`/`ARRAY_VIEW_TYPE_NAMES`; the counted `calloc` view's pinned text (one extra zero-row conjunct, tag text `typed view: an array of `signed char``); `array_view_candidate` must read `calloc` with `p_n__0`; check whether the marked wildcard row's end pin accepts `len(block_of(T))` (the prototype's files linted clean without a change, so it appears to). The `hcconst_*` files carry the same Viper as the variable-count ones apart from the constant argument.
- Risks as in part-h-vir.md section 9 (unit-wide array-allocation of `char`; `--strict-init` with a `None`-marked counted calloc not run [I]).
- Nothing in C2's lines looked wrong in the places I touched.

State file: `$S/il-analyst-h2-state.md`. Scratch: `$S/il-analyst-h2/` (st, st2, st3, silicon-hcconst.txt).
