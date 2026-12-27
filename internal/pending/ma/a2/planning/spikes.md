# The spikes of MA A2's planning (2026-12-26)

Run on this workstation with S15 session 2's frozen base, built from the pin move's Commit 1 (`9e83b3fe0d`): the binaries
`.claude/worktrees/s15/build/s15/s2/frozen/base/{cerastes,cerastes-fe}` and the include paths of its `base-wt`. One
verifier run at a time (the owner, question 1850), each in a memory-limited scope (`spikes/run.sh`: 8 GB, `--timeout=150`,
`--keep-vpr`); `spikes/seq.sh` ran a list in sequence; `spikes/fe.sh` runs the frozen front end (`A2_FE` and `A2_INC` point it at another build). **The three scripts name the
planning's scratchpad and that frozen base: copy and re-point them, never run them as they are.** The sources are in
`spikes/probes/` (with each run's diagnostics as `.err`), `spikes/models/` (with the logs `e1.log` to `e7.log`, the runs'
last lines, and the lint's output as `.lint`) and `spikes/run/`; the displays and the Viper files were not kept. Times are of a
machine with two other sessions running (load 30 to 50): compare them with each other, not with a quiet run.

Step 0 of the execution runs each file again on its own base and compares with the "Result" column; a difference is
reported before any code (plan §3).

## 1. What the front end shows today (`fe.sh --c23 --il_display <file>`; no verifier)

| File | What | Result |
|---|---|---|
| `p1.c` | `value_barrier`; `rdtsc`; `cpuid` into `regs[0..3]` with tied inputs; OpenSSL's three `mul_add` statements (`"=a"`, `"=d"`, `"+r"`, `"+d"`, `"+m"(rp[0])`, `"m"(ap[0])`, `"g"(0)`); `bn_add_words`'s statement (`asm volatile`, three `+` operands, three pointer inputs, `"cc", "memory"`); `__asm__("pause")`; `mfence` with `memory` | each statement is `stmk_asm` with `asm_entry`; the entry has `asm_string`, `gnu_asm_form: TRUE` (no such line for basic asm, which has `is_volatile: TRUE`), `operands`, `clobbers`; an operand has `aom_output` and/or `aom_input` (both for `+`), `constraint: <letters>` and `expr`; the `"m"` input is an `eok_subscript` of type `u64` with `orig_lvalue_type: const u64` (an rvalue of the place); `clobbers` holds `memory` only: every `"cc"` gives the warning `"cc" clobber ignored`; `"+a"(ret)` with `ret` not initialized gives the warning `variable "ret" is used before its value is set`; no variable has `address_taken`; the display prints `**BAD ENTRY KIND**` for each constraint node |
| `p2.c` | `[[foo::bar(r == a)]] __asm__(...)`; `__attribute__((unused)) __asm__(...)` | warnings only (`attribute namespace "foo" is unrecognized`, `attribute "unused" does not apply here`); the first attribute is on the asm entry's `source_corresp.attributes`; the statement's `attributes` is NULL |
| `p3.c` | `CERASTES_ENSURES(r == a) __asm__(...)` | error: `attribute "cerastes::ensures" does not apply here`, exit 2 |
| `p4.c` | a `const` output; a clobber of `rsp`; a clobber `redzone`; `"=@ccc"`; alternatives `"=r,m"`; names `[out]` with `&`; `asm goto` | a `const` output is a warning (`expression must be a modifiable lvalue`); `rsp`: error `register "sp" has a fixed purpose and may not be clobbered in an asm statement`; `redzone`: error `unknown register name`; the other four forms give no diagnostic |

## 2. The scratch build: `requires` and `ensures` with the asm target

A copy of `9e83b3fe0d`'s `src/`, `include/`, `scripts/`, `cmake/` and `CMakeLists.txt` in the scratchpad, built out of tree
against S15's `third_party` and generated EDG headers (targets `cerastes-fe` and `cerastes`, 6 jobs). **The one change:**
in `src/backend/register_attributes.cpp`, `{"requires", "(Xb)", "r", kTypeContract}` → `"r|a"` and
`{"ensures", "(R,Xb)", "r", kTypeContract}` → `"r|a"` (`spikes/register_attributes.diff`). The build is not kept.

| File | What | Result |
|---|---|---|
| `q1.c` (`--c23`) | `CERASTES_ENSURES(r == a) __asm__(...)`; `CERASTES_REQUIRES(a != 0 && cerastes_owns(*p)) CERASTES_ENSURES(... cerastes_old(r) ... cerastes_old(*p))` before an `asm volatile` with `"cc", "memory"` | no error (the `"cc"` warning only); each asm entry's `source_corresp.attributes` holds the attributes |
| `q1.cpp` (`--c++20`) | the same file | the same; the statements are `stmk_asm` in C++ too |
| `q2.c` | an undefined name in the clause; `CERASTES_ENSURES(res, r == a)`; a structure as the clause; `CERASTES_INVARIANT` on asm; `a++` in a clause; `CERASTES_REQUIRES(1)` on a file-scope asm | `identifier "nosuch" is undefined`; `attribute "cerastes::ensures" can name the result only after the parameter list of a function declaration`; `expression must have arithmetic or pointer type`; `attribute "cerastes::invariant" does not apply here`; **no** diagnostic for the side effect and none for the file-scope form |
| `q1.c` through that build's `cerastes verify` | | `rejected cerastes-unsupported_statement` at each asm statement (lines 3 and 6), nothing else: the registration alone accepts nothing |
| `q3.c` | `cerastes_old(high)` of a `register` variable in the `ensures` of an asm statement, in C23; the same contract over a copy `high0` | no diagnostic from the front end for either (the C spelling takes `&(high)`, which C forbids in code); through that build's `cerastes verify` only the two `unsupported_statement` refusals |

## 3. What the verifier says today, and models of what A2 builds (`run.sh <file>`)

A model is the call that an asm statement would be read as, written by hand: a declared function with the contract, and
the code around it.

| File | What | Result | Time |
|---|---|---|---|
| `t1.c` | `value_barrier_64` as OpenSSL writes it | `rejected cerastes-unsupported_statement` L5 | 0.1 s |
| `m1a.c` | `value_barrier_64` with the output by address (`owns(*o)`, `MUST_INIT`), and a caller that uses `r == a` | verified | 4.3 s, 5.0 s |
| `m1w.c` | a contract that says nothing of the output; the caller claims `res == a` | `error postcondition` L13 | 3.1 s, 6.4 s |
| `m1.c`, `m1b.c` | OpenSSL's `constant_time_select_64` over the barrier, and with the barrier taken out (`(mask & a) \| (~mask & b)`) | Silicon did not finish, both, in two runs each: the masks are not constants; not A2's | 150 s each |
| `m3.c` | two outputs by address and an in-out, all locals declared outside a loop, in every iteration; the invariant names the in-out's value and no permission | verified | 6.2 s |
| `m6.c` | an output's place that the contract also reads under another name (`blk(q, q)`) | `error permission` L11: "passes `*q` to `blk` twice, but one of the two places is to be owned and they may be the same object" | 4.5 s |
| `m5.c` | two outputs as one structure result | verified | 6.2 s |
| `m7.c` | **outputs by value:** the variable is assigned any value (`any_ul()`), then one call whose `ensures` names the new values; `value_barrier`, the high word of a 128-bit product (two outputs), an in-out in a loop | verified (3 functions) | 6.6 s |
| `m7w.c` | that reading with a contract that says nothing; the caller claims `res == a` | `error postcondition` L14 | 3.7 s |
| `m2a.c` | OpenSSL's `mul_add` as three calls (outputs by address, `"+m"(r)` as `rp` itself), the `add`/`adc` statement stated with a constant mask, and the whole two-limb equation as the function's `ensures` | verified | 31.2 s |
| `m2b.c` | `m2a.c` with the equation taken out of the `ensures` | verified | 148.4 s (the variance is large; not explained) |
| `m2.c` | a first text of `m2a.c` | `error overflow` L12, in the model's own `requires` (a fault of the spike's text: a contract is checked too) | 17.2 s |
| `m4d.c` | three ranges (`owns_range`, two `reads_range`) handed on in one call, nothing by address | verified | 28.3 s |
| `m4g.c` | one `reads_range` and one local's address | verified | 6.3 s |
| `m4e.c`, `m4f.c`, `m4a.c`, `m4.c` | an `owns_range` and the address of a local in one call (with one, two or three ranges; one or three addresses) | **exit 3**, "internal check: Silicon's own check of the precondition ... insufficient permission to access lvloc(block_of(t__0)).lv": an older limit of the tool, fail closed | 8 to 48 s |
| `m4b.c` | a pointer passed by value whose range the caller does not hold | `error lifetime` L21 (twice) | 8.3 s |
| `m4c.c` | `cerastes_old_value(n)` as a range's count | `rejected cerastes-unsupported_annotation` (a fault of the spike's text) | 0.1 s |
| `m8.c`, `m8b.c` | `cpuid`'s four outputs as four element atoms on one pointer (`owns(regs[0])` to `owns(regs[3])`), over a pointer parameter and over a local array | `rejected cerastes-unsupported_annotation` L4: "`owns(regs[1])` and `owns(regs[0])` in one `requires` (a parameter holds one range of each kind; decision 0060 item 3)" | 0.1 s |
| `m9.c` | a pointer-typed in-out through an owned cell (`const char **o_s`, `*o_s == s0 + n0`) beside a `reads_range` | **exit 3**, the same internal check as `m4e.c` | 7.2 s |
| `m9b.c` | a pointer-typed output by value (`s_new == s0 + n0` in the `ensures` of a function without a body) | `rejected cerastes-unsupported_expression` L7: "a comparison of two pointers in the `ensures` of a function without a body ... (decision 0037 item 12) (it asserts that two arguments are equal)" (`e6.log`; `e5.log` holds a first text of the file, refused for `res == res`) | 0.1 s |

The lint of the base (`CERASTES_JOBS=1 python3 scripts/lint_viper.py <file>.vpr`) is clean on the Viper of `m1a`, `m3`,
`m6`, `m7`, `m2a` and `m4d` (the six it was run on).

`t1.c`, `m1.c`, `m1a.c`, `m1b.c` and `m1w.c` were first run without a log; `e5.log` and `e7.log` hold their second runs.
In `m7.c` the value before an in-out is saved by hand (`BN_ULONG k_pre = k;` before `k = any_ul();`): the plan's item 4
(a) is that line.

## 4. Run time (`g++-16 -std=c++26 -fcontracts -Wall -Wextra -Werror -DCERASTES_RUN_CONTRACTS=1|2 -O0|-O2 -I include -I run`)

`run/a2run.h` holds the two forms as `cerastes_run.h` would: `CERASTES_ASM_REQUIRES(...)` is
`for (bool r_ = ([&]() { contract_assert(CERASTES_CLAUSE_(...)); }(), true); r_; r_ = false)`, and
`CERASTES_ASM_ENSURES(...)`, at level 2, `for (bool e_ = true; e_; e_ = false, [&]() { contract_assert(...); }())`.

| File | What | Result |
|---|---|---|
| `r_ok.cpp` | `bswapq` as an in-out under both macros inside an `if` without braces that has an `else`; `mulq` with two outputs under a 128-bit `ensures` and an atom; a `main` | exit 0 at both levels and both optimization levels; the `else` branch runs when the condition is false |
| `r_wrong.cpp` | the `bswapq` contract wrong by a byte | level 1: exit 0 (an `ensures` does not run there); level 2: "contract violation in function swap8(uint64_t, bool)::<lambda()> at r_wrong.cpp:9: CERASTES_CLAUSE_ [assertion_kind: assert, ...]", exit 134, at `-O0` and `-O2` |
| `r_old.cpp` | a false clause that uses `cerastes_old(x)` | exit 0 at both levels: not checked, as for a function's `ensures` |

## 5. Not measured

The clone of a clause's IL and its encoding under a view (T-B); the comparison that finds an operand's own expression in a
clause (T-I); a cell variable as `*param_ref` in a clone, and one element output (T-D); a view's result assigned by the
encoder itself and the lint on the encoder's own Viper (T-O); two `ensures` on one statement under the run forms (T-R);
anything on macOS (T-P); the time of whole functions of `x86_64-gcc.c`; `mul_add` with its operand `ap[0]` named in the
contract (`m2a.c` takes `a` by value).
