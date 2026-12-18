# test-mutator-p report 1 (M4.6 session 6, Part P)

**Outcome.** All three ports verify in both modes on first probe with no refused form and no workaround; 16 twins, each
fails with exactly the pre-registered line and category (one correction, below). Nothing needs a decision except the
timing/placement of the memcmp twins (below). No `run_tests.py`, `--check-headers` or viper_mutate run was made (not
authorised); I only parsed every new header with `run_tests.read_header` (all `Expectation`, no `HeaderError`) [R].

## Files (all new, tests only)
Ports, `tests/memory/verifast/`: `strlen.c`, `memcpy.c`, `memcmp.c` (header = expect, native-ok, mode, Expectation/probe
line, Port-of line, Adaptation, Left out, line map; body names `vf_strlen`, `vf_memcpy`, `vf_memcpy1`, `vf_memcmp`, q585).
Twins, `tests/memory/negative/`: strlen_{main_wrong_length, ensures_off_by_one, bound_dropped, main_no_terminator,
invariant_strict, main_vacuity}.c; memcpy_{test_wrong_value, body_wrong_value, test_short_dest, test_vacuity,
ensures_no_forall}.c and memcpy1_body_wrong_value.c; memcmp_{ensures_not_one, invariant_no_result, equal_no_compare,
vacuity}.c. Generators and probe logs (scratch): `build/m4.6/s6/test-mutator-p/` (`gen/ports.py`, `gen/twins.py`,
`gen/twin_table.py`, `twin-out/`, `fin-out/`).

## Ports: claim, probe, time [R: outputs in test-mutator-p/]
- `strlen.c`: `vf_strlen(const char*)` requires `cerastes_string(s) && cerastes_strlen(s) <= INT_MAX`, ensures string back,
  `0 <= r`, `(size_t)r == cerastes_strlen(s)`; for(;;i++) with break; `main` checks `vf_strlen("Hello, world!") == 13`.
  verified c23/c++20: frozen/base 4.9/4.6 s; frozen/c2 17.7/17.2 s (load average 25 to 39 on 16 cores).
- `memcpy.c`: `vf_memcpy`, `vf_memcpy1` (same text, as the original), `test()` with `char buffer1[7] = "Hello!"`
  and `buffer2[5] == '!'`; content claim `cerastes_forall(vf_same, dest, src, count)`, `dest` `CERASTES_MUST_INIT`.
  verified: base 11.2/14.4 s; c2 34.5/32.3 s (loaded).
- `memcmp.c`: `vf_memcmp` with `(r == 0) == vf_equal(p1, p2, 0, count)`; `vf_equal` is the port's own copy of vlibc's
  `__vlibc_bytes_equal` with its two `ensures` (the negated quantifier of q597), `int` indices; loop for(;;i++) with the
  original's breaks, invariant `0<=i<=count && forall(vf_same,p1,p2,0,i) && result==0`. Sign of the result is not claimed
  (the original claims none). verified: base 29.1/28.5 s; c2 c23 93 s (loaded, load 25 to 39). Native clang-21/gcc-16,
  C and C++, `-Wall -Wextra -Werror`: all four compile for each port.
- The probes of the ports on c2 for memcmp c++20 and of the three ports' final header form were not repeated (headers are comments).

## Adaptations worth the orchestrator's eye
1. **`0 <= count` is redundant.** A copy of memcpy.c without it verified in both modes (c2) and of memcmp.c without it too
   (base): the range atoms already imply a non-negative count. The clause stays (briefing); its twins could not fail and
   were dropped. Said in each Adaptation paragraph.
2. **strlen's invariant is redundant in each conjunct**: dropping `0 <= i` verified; dropping `(size_t)i <= strlen` verified
   (the measure's non-negativity row carries it). The `(size_t)i` cast of a possibly negative int in an annotation raised no
   `conversion` error in that probe. [R] probes `strlen_invariant_no_lower` (verified, c23/c++20) and `..._no_upper` (verified,
   c23); both twins dropped; the `strict` twin (`<` instead of `<=`) replaces them. Worth a look by whoever owns annotation
   conversions (is `(size_t)i` in an annotation modular? I did not investigate) [I].
3. `for (;; i++)` with `break` and an invariant before the loop: accepted as is (no `while` adaptation).
4. Everything else as the briefing lists (q585 names, `const`, bounds explicit, `int count`).

## Twins: pre-registered expectation and probe result [R]
All modes c23 + c++20 probed unless noted; one error at the marked line each, unless noted.
- strlen_main_wrong_length: check; strlen_ensures_off_by_one: postcondition at `return i;` (main's check follows the false
  contract: 14); strlen_bound_dropped: overflow at the `for` line (`i++`); strlen_main_no_terminator: out-of-bounds ("the
  buffer passed as a string is not shown to hold a terminator") at the call; strlen_invariant_strict: invariant-entry and
  invariant-preserved, both at the invariant line (c23 and c++20); strlen_main_vacuity: check. (c2.)
- memcpy_test_wrong_value: check; memcpy_body_wrong_value / memcpy1_body_wrong_value: invariant-preserved at that function's
  invariant; memcpy_test_vacuity: check; memcpy_ensures_no_forall: check in `test`; memcpy_test_short_dest: **correction
  (question 160), written in its header**: pre-registered `out-of-bounds`, the first run says `permission` ("calls
  `vf_memcpy`, which needs to own `buffer2[0..7)`, without owning it"), same line 47. (c2.)
- memcmp_ensures_not_one (postcondition at `return`), memcmp_vacuity (check), memcmp_invariant_no_result (postcondition at
  `return`): probed on frozen/base in both modes; memcmp_ensures_not_one again on c2 c23. memcmp_equal_no_compare
  (postcondition at the helper's `return`, one error, the second `ensures` holds): c2, both modes.

## Findings and things not produced
- **Slow failing memcmp twins (decision for the orchestrator).** Failing a proof over the quantified loop is much slower than
  verifying it. Under load average 25 to 39 (16 cores) I measured: memcmp_ensures_not_one 38 to 64 s; equal_no_compare 61/63 s;
  vacuity 50/57 s; invariant_no_result 136/182 s. Two candidates I **dropped**: `result = -1` -> `result = 0`
  (memcmp_less_branch_zero) hit the 300 s driver timeout in both modes on base, and `p1[i] <= p2[i]` (memcmp_less_or_equal)
  did not finish within 250 s (c23) nor 300 s on c2 under that load. Unloaded times are unknown. At the timed run: any of the
  four kept memcmp twins over 60 s should move to `tests/long/memory/negative/` with a `// timeout:` line (at least one
  cheap memcmp twin must stay outside: the twin rule, question 207; equal_no_compare/vacuity/ensures_not_one are the
  candidates). I did not move anything. The two dropped twins are not in the tree; their generated forms are in the table
  history only (`gen/twin_table.py` no longer holds them) [I: easy to regenerate].
- No reversed-sign twin for memcmp: the original's contract claims no sign, so a reversed `<`/`>` result verifies; not a bug.
- Viper-mutation survivors: not run (lane not authorised); twin kinds per port: wrong value in caller, off-by-one/short
  bound, weakened/strengthened postcondition, body wrong value (each of the two copy functions separately), dropped invariant
  conjunct, missing terminator, vacuity. The ports have no check that exercises vf_memcpy1 from a caller (the original has none).

## Processes / state
None left running (checked `ps`). State file: `build/m4.6/s6/test-mutator-p-state.md`. No file outside tests/memory/{verifast,negative}
(new) and `build/m4.6/s6/` written. `git status` shows only the 19 new files from me.
