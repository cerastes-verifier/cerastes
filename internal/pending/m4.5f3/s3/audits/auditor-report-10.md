# Audit G7 (M4.5f3 session 3): re-read of what Commit 5 took after the last re-reads, auditor report 10

Audit worktree `.../m4.5f3-audit` at `4813b112`; binaries `build/cerastes` 4372e6a574f4 and `build/cerastes-fe` 4f6a025dbb6a,
equal to `frozen/g7` [R, sha256]. Read-only; 2 verifier runs (one at a time), nothing left running [R, pgrep]. Notes and
probes: `build/m4.5f3/s3/audit-g7/` (`fe-E.txt`, `walk-*.txt`, `y03.txt`, `nat.txt`, `rerun-g6.txt`). Over the 30-minute
box (about 55 minutes), spent on finding 1. [R] = seen in output I produced or code I read; [I] = inferred.

## Verdict

**Blocking: 1 (record it open, Q-s3-8). Should fix: 1. Notes: 3.**

- The sixth round does what it says for character literals: G6's x01 (verify, c++20), x01e (walk) and x02e (walk with
  `--diag_warning=1665`) are refused on g7 [R, `rerun-g6.txt`].
- The premise it now rests on is false. Item 18 says the scan "reads every literal that such a paste can re-split" and that
  "an ordinary string literal is lexed again from the same opening quote". An unchecked paste (empty middle operand) whose
  left operand is a lone `'` (an unterminated character literal at the end of a line) re-splits an ordinary string. A
  C++20 program verifies; g++ and clang++ builds return 2 under `ensures r == 1` (finding 1).
- The lint change only adds refusals; I found no route. The harness `-D` cannot pass `__CERASTES__`, a reserved name or a
  non-`-D` option.
- The filed record paragraph has a literal `...` where its second closure was, plus stale claims (finding 2).

## Findings, ranked by reachability

1. **blocking, recorded open (Q-s3-8), take in the next round: a lone quote as the left operand of an unchecked paste
   re-splits an ordinary string literal.** Plain user code; C++ with any libc++ header.
   - Program `audit-g7/y03_lone_quote_verify.cpp`:
     ```cpp
     #include <cerastes.h>
     #include <utility>
     #define CAT3(a,b,c) a ## b ## c
     #define F2(x, e) x ## e )
     #define Q EAT(
     #define EAT(...)
     #define min 1
     int f()
         CERASTES_ENSURES(r, r == 1)
     {
         CERASTES_GHOST(int g = 0 + F2(CAT3('
     , , "' _LIBCPP_PUSH_MACROS Q \" "), ));
     #undef min
     #define min 2
         CERASTES_GHOST(int h = 0 + F2(CAT3('
     , , "' _LIBCPP_POP_MACROS Q \" "), ));
         return min;
     }
     ```
   - Results:
     - `cerastes verify --std=c++20` on g7: **verified, exit 0** [R, `y03.txt`].
     - Native builds with G6's `main_f.cpp`: **`f() = 2`** under g++ 15.2.0 and clang++ 23.0.0, both exit 0 with warnings only
       [R, `nat.txt`].
     - `cerastes-fe --c++20 -E` prints `return 1;` and the two ghost initializers holding the live `_Pragma("push_macro…")`
       and `_Pragma("pop_macro…")` [R, `fe-E.txt`].
     - The file-scope twin `y02.cpp` under `--cerastes_walk`: exit 0, two "multicharacter character literal" warnings, no
       `preprocessor_state_change` [R, `walk-y02.cpp.txt`]. `-E` gives `int r = 1;` [R].
   - Mechanism:
     - `CAT3('⏎, , "' X Q \" ")`: `b` is empty, so EDG records no paste for `c` (`prev_sect_len != 0`, `macro.c:8262-8264`
       [R]) and no #1665 check runs.
     - The joined text `'"' X Q \" "` is lexed again as the char literal `'"'`, then `X` live, then `Q`, `\` and `" "`. In
       the source, the same text was one ordinary string that the scan skips.
     - The lone `'` draws no diagnostic from EDG (y01 under `-E` and walk) [R].
     - The checked form `CAT('⏎, "x' N \" ")` is an error: #1665, "does not create a valid token" (`y01b_checked.c`) [R]. So
       the route needs the unchecked path that F2 was to close.
     - `F2(x, e) x ## e )` supplies the `)` that `EAT(` needs without pre-expanding `x` (`e` is empty, so no paste is
       recorded).
     - `_LIBCPP_PUSH_MACROS` is a tainted macro of system origin. Its name sits in the string, so the scan never sees it
       written, and it is not a concatenation of pool tokens.
   - Reachability:
     - C++ with any libc++ header [R].
     - C: not determined. It needs a tainted macro that does not come from an own file and that a re-split can invoke without
       a string-literal token. glibc's `__glibc_macro_warning1(m)` stringizes, but the escapes inside the original string
       break the pragma (`y04_lone_quote_verify.c`: front-end errors, not verified).
     - `__COUNTER__` hidden this way works in the ghost [I]. But the real code cannot read the counter without writing it,
       which is refused.
     - A lone `"` as the left operand gives the same re-split (`""` then live content) [I, not run].
   - Fail-closed fixes for the later round:
     - (a) **G6's F2**: refuse `## p ##` (an ordinary parameter that a `##` follows, after a `##`). This closes the unchecked
       empty-middle path whatever the literal kind. The checked path then hits #1665 (y01b) [R]. Cost: every three-operand
       paste macro is refused; the corpus effect is not determined.
     - (b) Refuse an unterminated quote (a lone `'` or `"` token) in own files and in reachable replacement lists. EDG accepts
       one silently [R]. This is narrower and enough for this program. It still leaves an argument [I] for the other left
       tokens: a raw prefix ends at or after the ordinary string's quote, G6's t05.
     - (c) Read ordinary string content as well. That flips the must-pass `pp_*_in_comment_string.c`. Not recommended.
     - (d) Have EDG record the paste after an empty section (`macro.c`, fork, M5b; an `internal/edg_bugs` candidate with the
       `__VA_OPT__` one).
     - Recommend (a), with (b) as a second guard.
   - Pins: y03 must-fail (verify, c++20); y02 must-fail (walk, default options); a must-pass control, e.g. `CAT3(0x1, , 'a')`
     (`edg-backend-p5/ok_chr3.c`), which verifies only if (a) is not taken. Add a lone-quote family to `attack.py` and
     `fuzz_names.py`. Today's families start the left operand with a pp-number or an identifier only
     (`edg-backend-p5-report-2.md`) [R, report].

2. **should fix: record 0074 item 18's paragraph as filed in `4813b112`.**
   `internal/decisions/0074-ghost-sequences-and-ghost-code.md`:
   - **:423, broken text** [R]. "which covers the pastes the front end does check; **...** inside a pp-number, a raw string
     literal's delimiter and content, and a character literal's content". The clause "the scan reports every maximal run of
     identifier characters" was replaced by a literal `...`. The orchestrator took the implementer's "becomes '... inside …'"
     (`edg-backend-p5-report-2.md`, item 1, bullet 3) verbatim. The record therefore lacks the very closure that round 6
     built.
   - **False, by finding 1** [R]:
     - :412-413, "the scan does not refuse that shape, it reads every literal that such a paste can re-split".
     - :414, "Three token kinds".
     - :418-419, "An ordinary string literal is lexed again from the same opening quote (Audit G6's probe t05: no re-split)".
       t05 tried only a raw-prefix left operand.
     - :446-448, "it relies on the literal reading above".
     - The same claim is in the code comments: `src/backend/annotation_checks.cpp:1943` ("probed, Audit G6's t05"),
       `src/backend/pp_scan.cpp:9-10` and `src/backend/pp_scan.h:7`.
   - **Stale** [R]:
     - :397, "after Audits G2 to G5 and five rounds". It is now six rounds and G6.
     - :398-399, the scan list ("ordinary literals, **raw string literals read as identifiers**") leaves out the content of
       character literals.
     - :425, "hidden in either": there are three kinds.
     - :443-444, "(pp-numbers and raw strings read as identifiers)": character literals are missing.
     - :440, "10390 of 10390 Viper outputs unchanged": the implementer's regen reports 10403 written, 10401 identical and 2
       new. That is [R] from the report; I did not run it.
   - True as filed:
     - :411-412, the empty-operand-section condition and `macro.c:8262-8264` [R].
     - :417-418, the character-literal route [R, x01 refused on g7].
     - :445-446, the ud-suffix over-refusal [R from code: `pp_scan.cpp` reads the identifier after a string's closing quote;
       not run].
     - :419-420, comments (t03) and header names: [I], not re-probed.

3. **note: the lint, `scripts/lint_viper.py` (`_assert_run_norms` :17189, `ghost_cell_reads` :17207/:17228, residue :17451).**
   - Both changes only add refusals [R, code]. Cell rows are now compared after `_squash` (whitespace removed), not after
     `norm_viper`, so GL2's l08d shape is refused. The residue words now match on a word boundary.
   - Not determined: `_squash` erases token boundaries (`v_x in v_s` and `v_xinv_s` squash alike). A row over a different
     cell would need the ghost index grammar to admit a keyword operator (`in`, `let … in`), plus a hand-made declaration of
     the glued name; otherwise Viper's type checker refuses it.
   - Reading `ghost_value_problem`'s index grammar for `in`/`let` would settle it. Comparing with the lint's Viper tokenizer
     would close it.

4. **note: the harness `-D` (`scripts/run_tests.py:333-340`, `:641-655`; `tests/README.md:380-385`).**
   - Closed [R, code and the self-test word list `scripts/test_run_tests.py:14467-14476`]:
     - `__CERASTES__` in every spelling the anchored regex can parse: `-D__CERASTES__`, `=0`, `(x)=1`.
     - Any `-U` or `--define_macro`, `-D X` with a space, and a second definition of the same name.
     - Behind the harness, the driver refuses reserved names (`src/driver/edg_args.cpp:168`), so `-D__cplusplus` and
       `-D_LIBCPP_PUSH_MACROS` cannot reach a test. It also trims blanks around a name (`:137-145`).
     - A value cannot smuggle a second option: it is one shlex word and one argv element.
   - Open, note level:
     - The name may be a cerastes name. `-DCERASTES_H` skips `<cerastes.h>`, including its fail-closed `#error`
       (`include/cerastes.h:31`, `:47-52`). Together with `-D'CERASTES_ENSURES(r,c)='` and similar, a `verified` test verifies
       with no contracts.
     - That is no more than a `#define` in the test file can do, and it is visible in the header [I]. Refusing
       `CERASTES_`-prefixed names in the harness, and perhaps in the driver, would close it.
     - By design, the native-ok compile builds another program: `tests/annotations/pp_cmdline_plain.c` defaults `VAL` to 2,
       which would fail its `ensures` natively. The README says so.

5. **note: the sixth-round code** [R, code].
   - Character-literal content goes through `report_runs` from the spliced copy, both bare (`pp_scan.cpp:589-592`) and
     prefixed (`:509-512`).
   - The scan's digit separator (`:393`) is language-blind. That is harmless because the driver takes only `--std=c23` and
     `--std=c++20` (`verify_main.cpp:202-210`), and both have separators.

## Reproduced [R]
- The frozen g7 hashes.
- G6's x01 (verify, c++20) refused at L3; x01e (walk, c23) and x02e (walk, `--diag_warning=1665`, c23) refused at L2 and L3.
- `macro.c:8262-8264`.
- y01, y01b, y02 and y03 (`-E`, walk, one verify, native g++ and clang++).
- The code readings above.

## Not reproduced
- The implementer's proofs table: the c23 verify of x01, attack.py's 135 cases, the fuzzers, regen and vprdiff, the self-test,
  rejections and fe_diff.
- The lint-owner's test runs and mutants, and `scripts/test_run_tests.py`.
- Whether y03's shape works in C (not determined: see 1).
- Whether `## p ##` occurs in pinned headers (F2's cost).
