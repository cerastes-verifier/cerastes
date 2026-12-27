Second cold read, limited to what changed. I ran nothing and wrote nothing. The repair closes findings 1 to 17 in intent, but the new overflow grid and the generated wrappers cannot be built as written.

## Findings

**1. BLOCKS: `call_arguments` cannot make the grid's call (items 4 and 5).**
- `check_program` requires `e.args[k]->type == f.params[k].type` and otherwise errors with "convert it" (`src/vir/check.cpp`, `call`, near 12665).
- `call_arguments` passes `expr(ops[i])` unchanged (`encode.cpp`, from 31793). It inserts no conversion, because the front end normally has. These builtins are `bool (...)`, so a `short` reaches a parameter of type `__int128` and the run ends as an internal error.
- The widening itself is fine: a value-preserving `Convert` adds no obligation (`lower.cpp`, `convert`).
- **Repair:** give `call_arguments` a small conversion hook and add it to §1's table. Otherwise `encode_builtins.inc` must build the arguments and repeat its duties: `--strict-init`, default arguments, the result type.

**2. BLOCKS: the 50 generic overflow views cannot have the wrapper item 6 describes.**
- Their printed contract is over `__int128` parameters with class ranges. A wrapper with those parameters passes 128-bit operands to the builtin, which item 2 refuses.
- The single `add`/`sub` class spans `[-2^63, 2^64-1]`, and no operand type of at most 64 bits holds that range.
- **Repair:** generate one wrapper per (view, real operand pair):
  - `add` and `sub`: `s64/s64`, `u64/u64`, `s64/u64` and `u64/s64`.
  - One narrow pair, so that the widening is exercised.
  - Range clauses that the C types already imply are dropped.

**3. BLOCKS for five views: `mul` of two unsigned operands into a signed `T`.**
- Here `e` is `unsigned __int128`. `BitAnd(...) - 2^(W-1)` is negative for half the values, and unsigned `Sub` carries a no-wrap obligation, so the view's `__wf` fails in the user's run.
- "`e` is outside `T`'s range" needs the constant `-2^(W-1)`, which `check.cpp:9876` rejects in an unsigned type.
- **Repair:** for this class, drop the lower-bound test and convert the `BitAnd` result to `__int128` before subtracting.

**4. BLOCKS Part B's commit: `scripts/run_selftests.py` is not in the places table.**
- `SUITES` must equal the `scripts/test_*.py` files on disk (`table_problems`; also pinned at `test_run_selftests.py:579` and `test_run_tests.py:5179`). A new `test_builtin_contracts.py` turns the stage red.
- §6 also says "`run_selftests.py` for each changed script", but that tool has no way to run a part.
- **Repair:** add the file to the table, and run single suites directly.

**5. UNSOUND (net gap): nothing ties the encoder to the grid.**
- The self-test, printer and golden list all iterate one enumeration. If it omits a combination that the encoder can still request, that view ships with no witness, no golden line and no wrapper, and every net stays green.
- **Repair:** `builtin_view` raises an internal error for any site not in the grid, with a self-test for that.

**6. UNSOUND (net gap, narrow): a fault in one rendering of a bounds-only clause.**
- Suppose `_pdep`'s C text says `r <= m`, but its VIR says `r < m || m == 0`.
  - The witness `return 0` satisfies it.
  - The wrapper verifies, because the VIR implies the C text.
  - The CPU run is green.
  - The twin "claim `r < m`" still fails, because of `m == 0`.
- Then `r = _pdep_u64(~0ull, 1); CERASTES_CHECK(r == 0);` verifies, and the CPU gives 1.
- A renderer that is generic over node kinds makes this unlikely, but item 6's claim that such a view "turns a twin green" is not true in general.
- **Repair:** for `_pdep` and `_pext`, add twins at concrete points where each bound is reached. With `x = ~0, m = 1`, the claims `r == 0` and `r == 1` must both fail.

**7. FAILS CLOSED, and the plan's text is wrong: 1818 does not work for several names.**
- **`__tzcnt_*` and `__rdtsc`:** `reject_reserved_name` (`encode.cpp:36128`) refuses any program declaration of a function whose name begins with `__`. `_tzcnt_u64` is a macro for `__tzcnt_u64`, so it is refused too.
- **§9's "the user's own contract serves":** false for the same reason for `__rdtscp` and `_blsr_*` (a macro for `__blsr_*`).
- **C++, the four `target` intrinsics:** `redirection()` refuses an `is_ifunc` callee that has a contract. So the use 1818 is meant for, an exact `_pext_u64`, works only in C.
- I could not determine whether EDG attaches such a contract to the representative or to a version. If it is a version, a test on the callee alone misses it, and the table silently ignores the user's contract. That is sound, but it contradicts 1818.
- **Repair:** list the names 1818 covers. Test the representative and every version for a contract. Pin the C++ outcome and correct the page's second half.

**8. EXECUTION GAP: the real-function witnesses are unmeasured and have no fallback.**
- `p_zero.c` proved only `x == 0 ==> r == 0`.
- The hard directions were not run: `r == 0 ==> x == 0`, `r == W ==> x == 2^W - 1`, and `r <= x`. The nearby `p_bit.c` timed out at 150 s.
- T-W covers only "a body cannot be attached".
- **Repair:** write the witness as a chain (`b = q % 2; q = q / 2`), which keeps the facts linear. Add an outcome for a timeout: the simple witness plus concrete twins, stated in item 8.

**9. EXECUTION GAP: the generated `main` must itself verify.**
- A loop over a constant array needs `in[i] != 0` for a symbolic `i`. The solver would have to enumerate the elements, and no spike verified such a `main` (`run1.cpp` was only compiled and run).
- **Repair:** generate straight-line calls with constants, as the existing tests do (`tests/run_contracts/pure.cpp`).

**10. NIT**
- "Verification" says `run_contracts.py` fails when a clause in `builtin_views.cpp` changes. The wrappers are checked-in files, so it fails only after regeneration. `builtin_contracts.py check` is what fails first.
- At `-O2`, g++ can inline the wrapper and fold the builtin on constants, so only the `-O0` run is sure to execute the instruction. Say so in item 8.
- Item 2's refusal of a redeclared table function is unreachable for compiler builtins. A declaration gives them a position, so 1(a) no longer matches, and `reject_reserved_name` reports `unsupported_declaration`. Part A's pin should expect that tag.

## What stays trusted after all the nets

- Each clause, on arguments the run did not try.
- For bounds-only entries, that the VIR rendering is no stronger than the C text (finding 6). For pinned entries the wrapper proof already forces the two renderings to agree.
- That gcc's function and clang's function are the same instruction.
- The encoder's choice of view and its widening, except where a wrapper or a hand-written test goes through them.

I found no fault in a clause tree itself that passes everything on a tried value, because both renderings share it and the CPU contradicts it.

## Checked and found right

- **Operand classes:** they are exhaustive for types up to 64 bits.
  - `add` lies in `[-2^64, 2^65-2]`, and `sub` in about `±(2^64 + 2^63)`, including unsigned minus signed.
  - Mixed `mul` is at least `-2^127 + 2^63` and below `2^127`; signed `mul` is at most `2^126`; unsigned `mul` is below `2^128`.
  - Adding `2^(W-1)` before the mask still fits in every class.
- **`BitAnd` with a low mask:** it lowers to the Euclidean remainder, which is right for negative `e` (`mask_rewrite`).
- **Swapping `mul`'s operands:** not observable. C leaves argument order unspecified, and record 0021 already refuses programs whose checks depend on it.
- **One view per call site:** Viper names stay unique through the id (`f_<name>__<id>`). Two calls on one line or in one macro expansion only share a source line. The witness argument holds, since only the id and position differ.
- **1818 on a compiler builtin:** a program cannot give one a contract. The declaration is refused.
- **The remaining 1818 cases:** every combination I traced ends in a clean refusal (`call_without_contract` or `unsupported_declaration`).
- **`tests/run_contracts/` rules:** a generated file needs `expect: verified`, `native-ok` and a `run-contracts:` line. No twin is required there.
- **Tag order:** `target_feature` in Part G, together with `_lzcnt_*`, satisfies the tag-coverage test.
- **Budget:** I count 103 views (50 generic, 18 typed overflow, 18 other builtins, 17 intrinsics), which matches "about 110".

**Not checked:** `short` operands in C++ (the probe used only `int`; widening is right either way), the token table on names like `f___builtin_ctz__7` (only a full check runs that stage), EDG's multiversion records, and all timings.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/src/backend/encode.cpp
- /home/matt/Documents/cerastes/cerastes/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/scripts/run_selftests.py
- /home/matt/Documents/cerastes/cerastes/scripts/run_contracts.py
