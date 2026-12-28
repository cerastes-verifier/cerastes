# Audit M3 (S15 session 5): question 1549's rule, and two repairs of the loop row; m2 `6276e3ea0840` to m3 `2816e5394a48`

Soundness-auditor (Opus), 2026-12-28, 19:46Z to 19:55Z. [R] = read in code or output I produced; [I] = inferred.
Binary: `frozen/m3/cerastes` (sha256 b0ad270f.., as in its SHA256SUMS; the working tree's `src/` equals the snapshot). Probes `audit-m3/p/`, outputs `audit-m3/out/`, runner `run1.sh`. `/*X*/`: a line that must carry an error.

## Verdict
**FAIL, one blocking hole in the rule of 1549: a clause that restates only the truth value is accepted, and a wrong program verifies** (`URGENT.md`). Everything else I tried of the rule holds. **The two repairs of the loop row PASS.**

## Issues
1. **Blocking. `(bool)a->number == (bool)cerastes_old(a->number)` counts as "kept its value".** `encode.cpp` 15878 (`unchanged_read_of`) and `check.cpp` 5794 (`kept_read`) peel `ToBool` from both sides;
   both new functions (`restates_leaf`) rest on them. This diff took the same peel out of `lower.cpp`'s `says_kept` only. The peel in those two is older than the diff (question 1547's rule), so 1547 has the hole too.
   The contract is true of a C function that writes 5 over 1 through a cast in a `malloc` block, and the owner's kept half still proves `number == 1`. Verified by cerastes, and the binary (gcc 15.2, linked with the C function) disagrees [R]:
   - `p/t1_truth.c` + `lib_t.c`: exit 4 (plain function); `p/e1_type_truth.c`: exit 4 (contract type); `p/e3_owning_truth.c` + `lib_e3.c`: exit 4 (`owning` parameter); `p/e4_guard_truth.c` + `lib_e4.c`: exit 4 (guarded);
   - `p/f5_ptr_truth.c` + `lib_f5.c`: a `const` POINTER member, both non-null: `a->p == px` verified, false in the binary (run on `out/f5_run.c`, the same program with the check returned).
   C++ accepts the clause too (`p/h7_truth.cpp`).
   **Repair:** take `ToBool` out of the peel in both functions; nothing else. The wrappers around the whole comparison are peeled elsewhere (`unwrapped`, `bare_claim`) and stay. By reading, the clause is then refused by the read rule of 1547 at the clause [I].
   No draft test is hit: the only two with such a clause (`const_mem_loop_bool_clause.c`, `_forgets.c`) have a function with a body [R]. It needs a refusal pin (plain function and contract type) and a self-test rejection beside `cm_unsaid`: today none of the 12 `const_mem_reject_{contract,silent}_*` nor the 5 new rejections has it [R, names and diff].
2. Note. `encode.cpp` 16137: `&*std::find_if(..)` dereferences `end()` if a type has `has_const_leaf` and no `const` leaf path. The one shape I know, a `const` member of an empty structure, is refused first and did not crash (`p/h2_empty.c`, `h2b`, `h2c`) [R]. An `internal_error` there would be cheap.

## The rule: what I tried and what held [R]
- **Refused, as it must be:** a clause under a guard the atom lacks: the result (`b4`), a parameter's value (`b5`), the wrong arm of `?:` (`i2`); over another object (`b2`), another type's member of the same name (`f6`), a sibling's member (`f7`, `i1`), one leaf of two in a `const` nested structure (`f2`);
  `!!L == !!old(L)` (`t5`), `(L != 0) == (old(L) != 0)` (`t8`), both sides old (`b9`), `cerastes_old(a)->number` (`b8`), only a mutable member restated (`b7`); the object given back under the result's name (`b3`); a `pure` call in the guard (`b6`).
- **Casts that lose bits, integers:** `conversion` where the contract is written, also when the `requires` bounds the old value (`t3`, `t4`, `t6`, `i4`). So `Convert` may stay in the peel.
- **Every way to a silent contract is refused:** a declaration first without the contract, or repeated without it (`a3`, `a4`); declared again after the call (`a5`); a redeclaration that adds or drops the clause (`a1`, `a2`: EDG #3607); a block-scope declaration (`a7`: #1835); through a plain function pointer (`a6`, `f9`);
  a silent function behind a restating type and the reverse (`a8`, `a9`); `const struct account *` (`b1`); a header (`c1`); a header marked `system_header` (`c2`); `extern "C"` (`d1`); a `const` through a typedef (`f1`); `owns(g)` that is called (`f9`).
- **A definition later in the file** passes the rule and its body is checked: the write through the cast is `permission` (`h4`). **`owns(a->k)`, `owns(*q)` of a `const` member structure** ask `write`, and the caller forgets the value (`f4`, both checks fail).
- **Accepted, and right:** the plain clause (`t7`), old side first and guarded (`j3`: `number` known, `balance` not), all leaves of a nested `const` structure (`f3`). (`j2`, a block atom in one arm and a whole atom in the other, is refused by decision 0047's rule.)
- **A lemma**, which the rule leaves out, cannot be without a body (`j1`: EDG #3639).
- **No tagged or untagged `inhale`, `assume` or `axiom`** in the added lines [R].

## The repairs of the loop row: PASS
- **Only value rows go** [R]: `Place::unsaid` is read at 35236 and 36162 (invariant and back-edge row, value only), `HeapArr::unsaid` at 35457 (value only), and a cleared `AtomPlace`'s `vs` drops its snapshot and value row (33675, 33725). `acc`, flag, range and liveness rows stand outside each condition.
- **A kept row is still proved** [R]: it is a loop invariant (plus `emit_assert` at a heap place's back edge), never assumed alone.
- **The cases of Audit M2 are repaired:** `r2_bool.c`, `u1_const_first.c`, `w15_written.c` verify now (`g1` to `g3`). Their wrong sides fail: `h8` (the truth clause, then `number == 1`), `h9` (`q->x` behind the loop), `i3` (`number` kept by its clause, `balance` lost) [R].
- `h8` shows the asymmetry of issue 1: the loop forgets under that clause, a straight call does not.

## Not determined, not run
- Issue 1's repair itself (I built nothing). A function in a real system header, a `noreturn` one (the implementer's probe, read only), more than one unit in a run: not run.
- The self-test, `run_tests.py`, the lint, the comparison with the base: not rerun by me. `reads(*p)` and member atoms: the record's boundary, not judged.
