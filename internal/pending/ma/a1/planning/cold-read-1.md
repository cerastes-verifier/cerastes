Cold read of `/home/matt/.claude/plans/make-a-plan-for-serialized-seal-of-81a2c158-59dc-4038-aaea-3afe7b0ed858.md` against `9e83b3fe0d`. I ran no verifier or compiler and wrote no file. I found no false clause in item 5's table. The problems are in what the nets prove, four steps that cannot be done as written, and some undeclared narrowings.

## Findings

**1. UNSOUND (net gap): a false but satisfiable clause passes every net for entries whose value is not pinned.**
- This affects `popcount`, `parity`, `_pdep`/`_pext` with a non-constant mask, and `_rdrand*`. Item 6 asks for the converse test only "where the contract pins the value".
- Example: the clause `(r == 0) == (x == 0)` slips from the popcount row into the parity row.
  - It is satisfiable by the witness `r = x != 0`.
  - The wrapper's C statement (`0 <= r <= 1 && r <= x`) still follows from the view, and the CPU run is green.
  - `if (__builtin_parity(x) == 0) CERASTES_CHECK(x == 0);` then verifies, and it is false for `x == 3`.
- Item 8 claims the residual trust is only "every argument the run did not try". For these entries the run tests the C statement, never the view's row.
- **Repair:** require these witnesses to compute the real function (bit sum, xor), or evaluate the view's own clauses on the CPU's (argument, result) pairs. Correct item 8, and add "satisfiable strengthening" faults to §6's battery.

**2. UNSOUND (net gap): 1810 and item 6 say every view is proved satisfiable for all arguments, but two families are open-ended.**
- The generic overflow views are keyed by (A, B, T, op), and `_pdep`/`_pext` by the user's mask. A finite self-test cannot cover either; "widths 32 and 64" is only a sample.
- The untested corners are the risky ones:
  - `T` narrower than the operands, and mixed signs.
  - `u64 * u64` into a signed `T`. Here `e` needs *unsigned* 128 bits, and the signed reduction then goes negative.
  - Mask `~0`: one run with `len = 64`, so `2^64` is not a value of the type.
  - Mask `0`: an empty sum.
  - Mask `0x5555555555555555`, the Morton use: 32 terms. 1813 dropped a 64-term sum for its cost.
- **Repair:** state the grid of type triples and masks. Say which signedness `e` has for each case. Give `m == 0` and `m == ~0` their own clauses. Reword 1810.

**3. UNSOUND in principle (no exploit found): the new branch skips the redirection check.**
- `callee_for_call` ends in `reject_redirected_call` (`encode.cpp:39600`), which catches asm labels, `redefine_extname`, weak, alias and ifunc.
- The heap path had exactly this hole. Audit B2 closed it with `heap_routine_usable` (`encode.cpp:38102-38116`), which also tests `reserved_rejected_`.
- The plan's branch sits before both. Item 2 refuses only "a contract or marker" on a redeclaration, not an asm label.
- The check cannot simply be reused, because `redirection()` refuses `is_ifunc` (`encode.cpp:36421`), which is T-X's C++ representative.
- I found no harmful case, since the header functions are `static` and always-inline.
- **Repair:** add the check to item 2, with `is_ifunc` exempt only under T-X, and pin an asm-label test.

**4. UNSOUND (net gap): the self-test and the encoder do not build the same out-parameter view.**
- Item 4 leaves the atoms to `finish_atoms`, an `Encoder` member (`encode.cpp:28279`). `builtin_views.cpp` is VIR-only, so the self-test must number them another way.
- `finish_atoms` also reads the *caller's* context when run mid-body: `cx_.stmt_pos`, and `bodiless` from `cx_.routine` (`encode.cpp:28485`).
- **Repair:** `builtin_view` sets the amounts itself (`requires` atom 0, `ensures` partner 0), and the encoder does not call `finish_atoms` on it.

**5. BLOCKS (T-N): its first outcome is impossible.**
- A failed `requires` puts its note at the clause's position, else the callee's (`lower.cpp:21312`).
- With one view per (entry, types) and its clauses at the first call, a failing second `__builtin_ctz` always names the first call's line. T-N forbids that.
- A probe with only one call would wrongly pass.
- **Repair:** settle it now, either with one view per call site (each adds a `__wf` method to the user's run) or with no foreign note. Make the probe two calls.

**6. BLOCKS (Part F as a commit): the tag `target_feature` has no test until Part G.**
- `RealTagCoverageTests` fails for any tag in `diagnostics.def` that no test names (`scripts/test_run_tests.py`, `tag_coverage_problems` from line 21401).
- No intrinsic is in the table before G, so nothing can raise the tag.
- **Repair:** move the tag to G, or move `_lzcnt_*` into F.

**7. BLOCKS (item 6 and acceptance 2): `__rdtsc` cannot have a failing witness.**
- Its `ensures` is "none", so every body satisfies it. Yet "an entry without its two cases fails".
- **Repair:** exempt entries with no clause by name, and pin that list.

**8. BLOCKS or weakens the net: `check.sh` is listed as "nothing", with any change a stop and a question.**
- `scripts/check.sh` pins `VIR_CASES_MIN=5497` and `VIR_REJECTIONS_MIN=1717` so that dropped cases fail.
- Sessions that add cases raise the floors (for example `1b5e1aeb98`, `0094e2f709`). About 60 witness cases need the same.
- **Repair:** add the two floors to the places table.

**9. FAILS CLOSED, undeclared: `MustInit` breaks the common uses under `--strict-init`.**
- `strict_init_arguments` refuses any argument of a marked parameter that is not `&x` of an `uninit` local or a marked parameter passed on.
- So `__builtin_add_overflow(sum, x, &sum)` and `_addcarry_u64(c, a[i], b[i], &r[i])` become `uninit_ref_initialized`.
- **Repair:** exempt views from that rule, or state it in 1812 and on the page with a pin.

**10. FAILS CLOSED, undeclared narrowing: a user's own contract on a table name becomes refused.**
- It is accepted today (spike `h2.c`), and the 1807 question told the owner that a user can already do this.
- It is also the only way to state an exact `_pext_u64` for a variable mask.
- Item 2 and Part G refuse it, but "Settled by the planner" does not say so.
- **Repair:** add it there for the owner's review.

**11. EXECUTION GAP: the places table and the assignments miss files.**
- `tests/README.md`: `test_run_tests.py:22839` requires every `NATIVE_POLICY_DIRS` entry in it, and it states today's allowed options (line 412). Nobody is assigned it.
- `run_tests.py` has five lists to extend, each pinned separately: `NATIVE_POLICY_DIRS`, `NEGATIVE_DIRS`, `TWIN_AREAS`, `ERROR_TWIN_AREAS`, `DUAL_MODE_DIRS`.
- `vir.h`: the leak rule needs `vlibc_routine` set (`vir.cpp:5371`). Its comment defines it as "a trusted vlibc declaration or a typed view of the heap", so using it for builtins widens a documented meaning.
- **Repair:** add both files, and allow the comment change.

**12. FAILS CLOSED: `bool` and enumeration *operands* of the overflow builtins are not covered.**
- Item 2 restricts only the result pointee and 128-bit operands.
- VIR's `Add` takes two operands of one Int type, so a `Bool` parameter would end as an internal error instead of a diagnostic (invariant 3). I did not check what EDG accepts here.
- **Repair:** convert `bool` to 0 or 1, or refuse it with a text.

**13. NIT, an unsound slip if misread: the node list under item 5 does not match the models.**
- It omits `BitAnd`, which the measured models use (`o1.c`, `m_store.c`, `m_bswap.c`).
- VIR's signed `Rem` truncates (`c_rem` keeps the sign of `a`). So `_subborrow`'s "`e mod 2^W` (Euclidean)" and the signed reduction are not `Rem`.
- **Repair:** write the exact VIR form of the reduction in the record.

**14. NIT: identification is wider than it needs to be.**
- Item 1(b) accepts any file under `system_dirs`, so a third-party header installed there that defines `_lzcnt_u32` with these types is taken for the instruction. Item 8 does state this trust.
- **Repair:** require the compiler's own resource include directory.

**15. NIT: the CPU net can be skipped silently.**
- `run_contracts.py` prints a note and succeeds when the lane is unavailable, and Part F adds a CPU-feature skip on top.
- Nothing in acceptance requires a run with no skip.
- The pin "a flag on a non-x86 host" cannot run on any machine §6 names, only on macOS CI.
- **Repair:** count the skips, require zero at the close, and name who runs the macOS pin.

**16. NIT: the Flips' proof hides itself.**
- `rejections.py` collects only `rejected` tests in fixed directories. Once the two files move and change their `expect:` line, they show as removed rows, not as `<verified>`.
- **Repair:** run the comparison once with both files unmoved.

**17. NIT: T-M can be decided now.**
- `check_macros_in_il` protects only names with `is_predefined` (`annotation_checks.cpp:1882`), so a `-D__BMI2__=1` is not covered. The edit in that file is needed.

**18. NIT: the consumer rule.**
- 1814's siblings (`_rdrand16_step`, `_pdep_u32` and others) have no named consumer, and "..." hides `_subborrow_u32`, `_pext_u32`, `__tzcnt_u32` and `_rdrand32_step`.
- **Repair:** list them all.

## What the two nets establish

- **Witness:** the sampled views are not contradictory. It says nothing about truth.
- **Wrapper:** the view implies the C statement, and g++'s own function meets that statement on the tried values.
- **Converse:** for pinned entries only, the view claims no more than the C statement.
- **Not covered:**
  - Findings 1, 2 and 4.
  - Clang's own functions, because the run uses gcc's header while the front end reads clang's. Item 8 states this only in general terms.

## Checked and found right

- **Table, by hand:**
  - `ctz`, `clz` and `ffs` at 1, the top bit, all ones and `INT_MIN`; `lzcnt`/`tzcnt` at 0.
  - `r <= x` for `popcount`, `parity` and `pext`; `r <= m` for `pdep` and `pext`.
  - `bswap`; the carry with any nonzero `c`; the borrow at `0 - (2^64-1) - 1`; `mulx`.
- **`pdep`/`pext` formulas:** both are right for `0b10110110` and `0b10000001`, including the order in which bits of `x` are consumed.
- **`e` in 128 bits:** signed fits every 64-bit case except `u64 * u64`, which fits unsigned.
- **Headers:** clang 21's signatures match the table. gcc 16's target pragmas match item 7's flags. `_mulx_u32` exists only off x86-64 in gcc.
- **Gates:**
  - Contracts, checks, invariants, measures, `pure` bodies and folded constants return before the branch.
  - Lemma calls use another path that requires a lemma.
  - Dynamic initializers of globals and `static` locals are refused.
  - A builtin inside an `assert` condition does reach the branch, and the plan never mentions it.
- **`call_arguments`:** `callee` is used only for `byte_shape_of`, a map lookup.
- **`fns_` and `atom_edges_`:** skipping them is safe if `vlibc_routine` is set.
- **Macros:** a user's `-D__BMI2__` and every `-U` are already refused. A program macro expanded inside a system header is refused outside `#if` and `#elif` lines, so header bodies cannot be rewritten.
- **Lane rule 2:** apart from the two flips and the three macOS shape tests, no file under `tests/` or `doc/` calls a table name, and none passes an `-m` option. The `config_read_*` tests only name `__builtin_expect` inside `__has_builtin`.
- **Part D:** `run_contracts.py` can do it unchanged. Part F's additive flags need the planned change, because today flags go with `refused` only.

**Not checked:** the `.il` dumps, EDG's `targeted_versions`, any timing, and macOS behaviour.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/src/vir/vir.h
- /home/matt/Documents/cerastes/cerastes/src/driver/verify_main.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/run_tests.py
- /home/matt/Documents/cerastes/cerastes/scripts/run_contracts.py
