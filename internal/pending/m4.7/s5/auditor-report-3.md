# Audit K (M4.7 s5, Commit 6b, question 749: `K *const *`) — auditor report 3

**Verdict: no wrong program verified. Soundness blocking list: empty. One fail-closed defect on correct programs that I recommend fixing or pinning before the commit (S1), three test gaps (S2 to S4), notes.**

**Report file not written.** My role's instructions forbid writing into the repository and writing report files, so `$S/auditor-report-3.md`, `$S/audit-k/` and a state file do not exist. This hand-back is the report: save it yourself if you want the file. Probes, scripts and every run's output are in `/tmp/claude-1000/s/390942999864/scratchpad/audit-k/` (`src/` 184 probe files, `out/` 443 run outputs and kept `.vpr`, `sil/`, `run.sh`, `cmp.sh`, `reg.sh`, `gen*.py`, `res*.txt`). A reboot can clear it; copy what you want to keep. I wrote nothing under `$W`; no process of mine is left.

Object audited: frozen `$S/frozen/q1/cerastes` (SHA256 equals `SHA256SUMS`, and is byte-identical to `$S/q749-wt/build/cerastes`) [R]. `$S/q749-wt` holds ref q1's blobs for `encode.cpp`, `check.cpp`, `lower.cpp`, `selftest_cases83.inc`, `selftest_cases84.inc`, `scripts/lint_viper.py` [R: sha256 against `git show refs/tmp/m4.7-s5-q1:<f>`]. Every run went through `$S/tools/memrun timeout 300`, two at a time, C23 and C++20. Elapsed about 30 minutes.

## Should fix

**S1. Two lends of one `const` table in one full expression lose the table's values in the caller: "internal check … cerastes bug", exit 3, on a correct program.** Fail closed, not a wrong verification. Both modes. [R]

Reproducer `/tmp/claude-1000/s/390942999864/scratchpad/audit-k/src/n8_plain_use_fn.c` (with `inc`, `dec`, `static unop const table[2] = {inc, dec};` and the `run` of `fnptr_kconst_pass_table.c`):
```c
static int f(int x)
{
  return run(table, 2, 0, x) == run(table, 2, 1, x);
}
int main(void) { return f(1); }
```
Command: `. $S/q749-wt/build/env.sh; $S/tools/memrun timeout 300 $S/frozen/q1/cerastes verify <file> --std=c23` (also `c++20`), with `CERASTES_VERIFY` and `CERASTES_FE` set to the frozen files. Output:
```
cerastes: error: n8_plain_use_fn.c:34: internal check: Silicon's own check of the postcondition of `f` (cerastes bug: Postcondition of f_f__6 might not hold. Assertion loc(GB_table__0(), 0).v_fn_1_int_x20_x28int_x29 == 1 might not hold. (program.vpr@340.11--340.63))
```
and the same for index 1; exit 3.

- **Other forms that hit it** [R]:
  - `i12`: `return (rd(table) == 1) == ((rd(table) == 2) == (holder(1) == 3));` in `main`: exit 3 at the holder's precondition.
  - `n4`: `h3(rd(table), rd(table), 1)`: exit 3.
  - `n2`: after such an expression, `unop const *p = table; CERASTES_CHECK(p[0] == inc);` fails `check`.
  - `n7`: after such an expression, `p[0](r)` fails `null-dereference`.
- **Forms that verify** [R]: the same calls as separate statements (`i8`, `n3`, `j4`); one lend beside a holder call (`i4`); `two(table, table)` then a check (`h1`); a mutable local table lent twice in one expression (`n5`); the integer analogue of each (`i10`, `i14`, `i17`).
- **Cause.** The Viper of `i12` and of its integer twin `i17` differs only in the integer range rows over the cells (the callee's `requires` and `ensures`, the caller's pre-call `assert`) [R: normalized diff]. Adding one row that reads the cells to the callee's `ensures` (`forall k … ==> loc(…, k).v == loc(…, k).v`) in the kept Viper of `n8` makes Silicon verify it: `sil/n8_orig.vpr` 2 errors, `sil/n8_readrow.vpr` "finished verification successfully", run directly with the driver's options [R]. So the caller's knowledge across lends rests on a read of the cells while the kept and the returned share are both held; the integer range row does that by accident, and a K cell has none (item 2) [I].
- **Where.** No line of the diff is wrong. The removed `lend` test in `ro_walk` (`src/vir/check.cpp`, hunk at -11731) makes the lowering's range rows for an `is_fn` element reachable from a read-only block.
- **Decision for you.** Either a value-keeping row for a read range over K cells (lowering, plus the lint's shapes), or a pinned known limit with a test. I did not design the fix.

**S2. The new refusal has no test.** "a conversion in a contract that adds or drops a qualifier of the pointee (`K **` to `K *const *`)" (`src/backend/encode.cpp`, hunk at +25986) is pinned by nothing in `$S/edg-backend-c/q749` [R: grep]. It is reachable: `requires(… && t != u)` with `unop *t, unop const *u` is refused with that text in both modes (`e2_contract_mixed_ne.c`) [R]. Also unpinned, though each is refused in my probes in both modes unless marked [R]:
- `K *const *const *` and `K *const **` parameters (`d01`, `d02`);
- a `static` local, an array element, a function type's parameter (`d05`, `d08`, `d09`);
- `(unop *)table`, `const_cast` (C++ only), a `void *` round trip (`l15*`, `x01`, `l16*`);
- a quantifier's `K **` parameter given a `K *const *` (`r13`); `check(nn(p))` (`e4`);
- K1 against K2 through the `const` at initializer, assignment, `?:`, `==` (`k02` to `k05`, `k08*` to `k11`); the redeclarations were run in C23 only (`k06*`). Only the argument site has a test.

**S3. `fnptr_kconst_callee_holds.c` verifies in C23** (exit 0; C++20 gives `permission @ L33`) [R], as the builder reports. Until its body reads `table[i]` with an `int i`, C23 has no must-fail for "the callee holds the table and receives it" in the q749 set. The rule itself holds in both modes: `h2_callee_names.c` (`permission` at the call), `x1_impl_holds_table_run.c` (the callee reaches a holder through K), `$S/edg-backend-c/probe3/fold.c` [R].

**S4. An existing test is red at ref q1** (invariant 1, yours or the owner's). `tests/memory/negative/fnptr_cell_reject_pointer_to_const_cell.c` at q1 and in `$W` still expects `@ L16` and `@ L23`; the frozen binary reports only line 23 [R]. The copy in `$S/q749-wt/tests` already has L16 dropped (its hash differs from q1's) [R]. Dropping that `expect:` line needs the reason in the commit (the owner's answer (a) to 749).

## Notes

- **N1.** Ref q1 changes only `encode.cpp`, `check.cpp`, the self-test and `internal/encoding.md` [R: `diff --name-only`]. Invariants 2 and 8 are met only by what you add to the commit (the q749 tests; the page's words on `K *const *` and on C folding `table[0] != NULL`).
- **N2.** The lint at ref q1 reports 362 problems on four lent-table programs, all Part R shapes (276 are "a quantified permission over a function pointer's field: an array of function pointers is not built"). `$W/scripts/lint_viper.py` reports the same four clean [R]. Neither p1 nor q1 carries the lint that knows Part R; not 6b's.
- **N3.** A `K *const *` parameter whose address is taken is accepted: `(*&p)[0]` verifies in both modes (`l32b`) [R]. Every use that keeps the address is refused by type (`l32`, `d03`) [R]. The record's sentence reads either way; say which is meant.
- **N4.** `fn_type_of` tests `const` only on the pointer to the function; middle levels `continue` before the test. So `unop **const *const *` (K ** behind two `const` middle pointers) is accepted (`l23`: exit 1, `lifetime` only) [R], as is `K **const *` (the builder's note 3). Drops of those are refused (`l22`, `l22b`, `d04`) [R].
- **N5.** Rule (C) has nothing to be blind to. An output atom with a `const` K pointee cannot be written: a `K *const *` result is refused (`d07`), `K *const **` is refused (`d02`), and an `ensures`-only atom over a parameter of a bodyless function is refused for plain and `const` alike (`c05` to `c09`, `c11`) [R]. The baseline (C) refusal triggers (`c10`) [R].
- **N6.** A conversion that adds `const` at depth 1 or more inside a contract is now refused where p1's `peel_fn_casts` read through it [I, not probed]. Fail closed.

## Attack coverage (every wrong program failed or was refused) [R]

1. **`const` lost.** 51 C/C++ forms and 10 C++-only: argument, initializer, assignment, `return`, both `?:` orders, structure, array and compound-literal initializers, comma, `auto`, `typeof_unqual`, global and `static` initializers, `*pq = table`, redeclarations, block-scope `extern`, casts, `void *`, function-pointer types, `&table[i]` forms, stores, templates, references, range-for, structured binding. All exit 2. C `return` is the only warning-only site; it is refused by the new text.
2. **The lent half.** Twice in one call, callee reaching a holder, loops, a local kept across a call, loop and scope end, one of two tables, `p == q`, declared-only callee, range too long or offset. Every marked wrong line reported (`h1` to `h5`, `r01`, `r09`, `r10`, `x1` to `x3`, `y2`); the right twins pass, except S1's forms.
3. **Values.** Receiver knows nothing, wrong value after `p = other`, null element, uninitialized local table, mutable table written behind a `const` pointer, reader and writer of one table: `v1`, `e1`, `u1`, `u2`, `r12`.
4. **K through the `const`.** 20 forms (`k01` to `k14c`), all refused with the function-type text, `annotation_mismatch` or `forall_argument_mismatch`.
5. **Termination.** 8 forms through `run`, declared-only range and single-cell callees, local pointers, a mutable table for the `const` parameter, indirect: all `function_pointer_recursion`.
6. **`ro_walk`.** A contract naming the table, `t == table` in code and contract, `owning`, `must_init`, `ref_to_uninit`, `owns`, an `extern` table without initializer, predicate, pure call in code, `restrict`, `[static 2]`: all refused. A `static` local table and a C++ `constexpr` table lend correctly.
7. **Regressions.** 24 existing tests over `const int *`, `int *const *` and qualifier conversions agree with their `expect:` lines by verdict class (lines and tags not compared).

## Builder's claims

- **Reproduced** [R]:
  - self-test: 5119 lowering, 1529 rejection, 0 problems; seven `fnptr_kc_*` cases (2 `verified`, 5 with an expected error);
  - the q749 tests: 54 runs, 53 agree by verdict class; the one that disagrees is S3;
  - front-end errors 167, 144, 513 in both modes; the forms he probed in C only are errors in C++ too.
- **Not reproduced:** the 1249 Viper/map entries identical to p1, the 244 rejected tests, self-test byte identity with p1, the tag of `fnptr_kconst_reject_member`, the format check, Silicon on the seven self-test cases.

## Not reached

`check.sh`, the suite, mutants, doc examples; C++ lambdas, default arguments, member functions, deduced `T = unop const`; a `K *const *` local stepped across loop iterations; a matrix row or compound-literal table given to a `K *const *`; `noreturn` lends over K; whether the integer path's framing rests on its range row beyond the one diff and one Silicon experiment.
