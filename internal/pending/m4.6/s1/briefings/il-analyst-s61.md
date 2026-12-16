# The second il-analyst, M4.6 session 1: spikes S61 (Silicon, in emitted form)

Read first: `build/m4.6/s1/briefings/common.md` (rules for every agent), then the plan
`.claude/plans/m4-6-chars-and-strings.md` §1 and §2 (all of record 0075's rule text: items 3 to 11, 14, 16 and 17
closely, and **the S61 table**); `internal/pending/m4.5f3/planning/spike-str.md` (the planning's runs: sections
"S2a", "S2a+" and "Cross-cutting findings" closely; its files are in
`internal/pending/m4.5f3/planning/spikes/str/`: `pre.vpr` the prelude it used, `s2a_body.vpr`, `s2a_all.vpr`,
`s2a_upcase.vpr`, `s2ap_all.vpr`, `run.sh`, `runs.log`); `internal/pending/m4.5f3/planning/ports.md` section 3
(VeriFast's `strlen.c`, `memcpy.c`, `memcmp.c` and its `string.h` contracts). For the emitted shapes: record 0060
items 3, 4, 6, 8, 9, 11 (`internal/decisions/0060-ranges-in-contracts.md`: a range atom's rows, its amounts at a
call, its loops), record 0061 item 3 (quantifiers), record 0065 items 13, 14 and 16 to 19
(`0065-pointer-arithmetic-and-heap-arrays.md`: pointer locals tied to a root, `cerastes_old` in a quantifier, the
counted heap block and `calloc`'s zero line), record 0041 items 4 and 12 (`program_start`, the global facts, the
implicit atom of a `static` local), record 0074's prelude (a fixed-text prelude block, `sq_*`) for S61 (b)'s second
branch; and real emitted files: emit them yourself with `build/cerastes verify <file> --keep-vpr` once the build
exists (an `owns_range`/`reads_range` function over `signed char`, `char` and `unsigned char`; a loop over a range;
a `calloc(n, sizeof(int))` block; a program with a global and `main`).

**Your files:** nothing in `src/`, `tests/`, `scripts/` or `doc/`. Everything under `build/m4.6/s1/s61/`. Your
fixtures go to the test-mutator, who commits them as `tests/viper-smoke/memory/s61_*.vpr` with their twins: write
them as finished `.vpr` files with a header comment each (what it shows, the expected outcome: verifies, or the one
error id and line), **in the emitted style** (the lint's style: one statement or clause per line, today's field
names, which for a character cell are by width and signedness: plain `char` and `signed char` share
`v_schar`/`d_schar`, `unsigned char` has `v_uchar`/`d_uchar` (`cell_suffix`, `src/vir/lower.cpp`); the spike's
`v_char` is not emitted; no `inhale` or `assume` without `// cerastes:inhale-ok <reason>`; every function with a
`decreases` line). **Machine share: 1 verifier run at a time** (one Silicon `java`). Role name for report and state
files: `il-analyst-s61`.

**Silicon.** Until this worktree's bootstrap is done (`build/env.sh` appears; the edg-backend is building it), use
the main checkout's pinned tools read-only: `SILICON_JAR=/home/mborland/Documents/cerastes/cerastes/third_party/
silicon/target/scala-2.13/silicon.jar` (pin `6b540aa4`), `Z3_EXE` = the pinned 4.16.0 under
`/home/mborland/Documents/cerastes/cerastes/build/tools/` (find the `z3` binary there), Java 17
`/usr/lib/jvm/java-17-openjdk-amd64/bin/java`; the command line cerastes uses (`src/driver/silicon.cpp` about lines
76 to 95: `-Xss128m -jar <jar> --z3Exe <z3> --numberOfErrorsToReport 0 --numberOfParallelVerifiers 1`,
`--exhaleMode=2` when the file declares a predicate): copy it exactly and say what you ran. Time each run with
`date +%s%N`; say what else heavy was running at the time (the edg-backend's EDG build and baseline will be).

## The spikes (the plan's S61 table; each outcome row says what is built)

- **(a) The atoms.** Item 5's rows for `cerastes_string(s)` with the **bound row** (`sl + 1 <= SIZE_MAX`, i.e.
  `sl_s + 1 <= 18446744073709551615`, in place of the spike's block-length `requires`: question 589, no block-length
  fact and no axiom), the ghost formal `sl_s: Int`, the read range `(s, sl_s + 1)` with its flags, type range and
  liveness, `s[sl] == 0` and the non-zero row; `strlen` in index form (`size_t i`, `while (s[i] != 0) ++i;`,
  invariant, measure `sl - i`) with `ensures res == sl_s`; callers of item 6's cases (ii) (pass-through `sl_p`; an
  offset `p + i` with `sl_p - i` and the row `0 <= i && i <= sl_p`) and (iii) (a named local array filled and
  terminated, `str_fz(B, off, end) - off`, with the "some element is 0" row at the call); and the spike's `upcase`
  under `cerastes_owns_string(s)` (the owned range `(s, sl + 1)` at `write`, its two loop invariants, the `ensures`
  that restates both value rows for the same `sl`). `str_fz` is item 7's fixed text (the spike's `fz`, renamed,
  with the character field). Outcome rows: verify within twice the spike's times (s2a_callee 3.0 s, s2a_all 3.9 s,
  s2ap_all 4.4 s, s2a_upcase 2.7 s), twins fail at mapped rows (a stored zero; a moved terminator; a caller with no
  terminator; a wrong length; an offset past the length) → items 3 to 7; **the owned atom alone fails → it is not
  built, the orchestrator tells the owner** (583 falls back to its second option); else STOP and report.
- **(b) Read-only static storage.** Item 8's literal block (`LIT_<k>`: a pointer constant at an unknown offset of an
  unknown static block, long enough for the bytes and terminator; how do you declare it without an axiom? A
  `function LIT_k(): Ref` with no body and pure facts carried as hypotheses, as 0041 item 4's global facts are) through
  `main` → `f` → `g`, `g` reading it and calling `strlen` (13 bytes, `"Hello, world!"`), each function holding item 9's
  implicit read atom with the bytes as value rows; `program_start` handing out `write / (L + 1)` of each cell and the
  liveness; per-cell value rows at 16, 64 and 256 bytes (time each); `"abc"` beside `"bc"` (a `check` that
  `p + 1 == q` and one that `p + 1 != q`: **both must fail**); a write through the literal (must fail
  `permission`); a `const` table (item 11 (b): a `GB_` block at `write / 2`) read at a variable index. Outcome rows:
  all verify, 64 bytes within 30 s → items 8 to 11 as written; too slow → one quantified row over a constant
  sequence (record 0074's prelude) and re-time; still too slow → value rows only in the functions that name the
  block, from a trusted bodiless method per block (report; the orchestrator takes it to the auditor and the owner
  first); over 120 s at 256 bytes in every form → a longer literal or `const` array is refused (a listed limit:
  report the measured threshold).
- **(c) The library.** Item 14's helpers (`__vlibc_byte_same(k, a, b, n)`, `__vlibc_byte_is(k, s, c, n)`,
  `__vlibc_bytes_equal(a, b, i, n)` recursive from the front with measure `n - i`) as `pf_` functions in the emitted
  form of record 0062 (`internal/decisions/0062-pure-functions.md` items 6 to 9: the `pf_` function, its rows at an
  application, `f__wf`); the six contracts of item 14 and the six bodies in index form over plain `char` (the
  draft rules: `.claude/plans/m4-6-vlibc-string.md`, "The work", item 1; if the vlibc clone's branch `m4.6-string`
  has commits, read its `src/string.c` with `git -C /home/mborland/Documents/cerastes/vlibc show
  m4.6-string:src/string.c`, never write there); a caller of each; `ports.md`'s `test()` (`memcpy` into a buffer, then
  `buffer2[5] == '!'`); `strlen` after `strcpy`; `memset`'s value for `c` from -128 to 255 (the byte as plain `char`:
  `c - 256` when `c >= 128`). Outcome rows: verify → item 14; `strcmp`'s guarded clause not well formed → the helper
  takes both lengths (say which form works); a body needs a lemma → write it (record 0074 item 16's form) and report;
  a contract no body meets → STOP.
- **(d) The heap.** A counted character block from `calloc(n, 1)` with the zero row (record 0065's n-slot block,
  character element; `calloc`'s zero line as one quantified row), then `strlen` of it (0; case (iii) of item 6 over
  the block). Outcome: verifies → item 16; else `calloc`'s line stays M8 (report: the owner is told).
- **(e) The entry.** `program_start` with item 17's rows (`0 <= argc`; a read share of `argv[0 .. argc]` with its
  flags and liveness; `argv[argc] == null`; each `argv[i]` below `argc` well formed and non-null); `main` looping
  over `argv[i]` counting non-null entries; `argv[i][0]` (must fail `permission`). Plus a vacuity twin (`assert
  false` after `program_start`: must fail). Outcome: the loop verifies and the read fails `permission` → item 17;
  else STOP.

For every fixture: a vacuity twin where it matters (an `assert false` at the end of the body must fail). Report as
`il-analyst-s61-report-1.md`: one table per spike (fixture, outcome, time, the row of the table it selects), the
fixture list with what each shows and its expected outcome, and **the exact texts** the encoder will print (the
atom's rows, `str_fz`, the call's ghost argument and rows, the literal block's declaration and `program_start` rows,
the entry's rows): the il-analyst's emitter and the lint-owner's rules will copy them from your report. Put
`str_fz`'s final text alone in `build/m4.6/s1/s61/str_fz.vpr`.
