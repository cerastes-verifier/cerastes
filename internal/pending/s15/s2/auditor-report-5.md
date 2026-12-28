# Re-read of Part G2's fixes: NO WRONG PROGRAM VERIFIES. Nothing blocking; one should-fix (missing pins), six notes.

Diff read: `src/` 19e827d65d..e9462d39c2. Binary `frozen/g2b` (its SOURCES hashes equal the commit's five files). [R] = run or read by me, [I] = inferred.
114 probe files in `audit-g3/p/`, outputs `audit-g3/out/`; a `.c` file ran in c23 and c++20 (`*.C23.c`: c23 only). No `inhale`, `assume`, axiom or `trusted` row is added in `src/` [R grep of the diff].

## Blocking
None.

## Should fix
1. **No test pins the refusals of a FOLDED function-pointer member** (invariants 2 and 3). [R: no `const_stat_struct_reject_*` file of `g2-wt/tests/memory/negative` names such a member.] All of them hold today, by my probes only:
   - another contract type: `fk2 *q = T.f;` with `T.f` of type `fk1 *` (`b10` to `b16`, `b19`, `b21`, `b25`, C and C++). This one matters for soundness: it is the conversion site of record 0076 item 4.
   - `T.f` of a C++ `constexpr` structure in a `requires` or `ensures` (`g03`), `T.f` in a `pure` body (`g06`, `g09`), in a `static` or global initializer (`i03`, `i04`).
   - at namespace scope: a structure that holds a function pointer (`m03`), a pointer member naming a variable defined below (`h02`).
   Two files would do: the conversion (C and C++), and the namespace-scope pair (C++).

## Notes
2. **The C++ `constexpr` pair is not in the snapshot commit** (`const_stat_struct_fn_value_constexpr.cpp` and its `_wrong`). Both are in `g2-wt` and give their headers' outcomes with g2b [R]. They must go in with the code.
3. **`struct T { int a[P.x]; };` at namespace scope is refused** ("a member access in a contract ...", `a05.cpp`), though `int arr[P.x]` and an enumerator work. `encoding.md` says "a bound" without this limit. Fail closed.
4. **A wrong program still prints exit 3 beside its message:** a store to `p->m1` under `reads` in a loop, in a holder of a `const` scalar (`d02.c`, `l1`): `permission` at the line plus the internal check. Better than g2a, which printed the internal check without the `permission`; without the `const` object it is `permission` alone (`d02n.c`).
5. **Keepers end in `permission` plus exit 3** where the caller has only `reads(p->m)` (`c01`, `c04`): record 0075's listed limit. With `owns(p->m)` it is `permission` alone (`c03`, `j02`, `m01`).
6. `ops c = T;` (a copy of a nested `constexpr` structure with a function pointer) is refused with a text about brace elision; the same in g2a (`h00.cpp`).
7. `T.f == U.a.f` in C, two members that hold the same function, is refused with the "member access in a contract" text (`b01`, first form; I removed the line). Fail closed.

## Attacked and held [R]
**1. Member amounts (`own_param`, `own_live_cell`, loop snapshots)**
- By reading: `own_cell_perm` and `own_live_perm` only subtract terms that are `write / 2` or `none`, so an amount is never above the old one; the group's liveness is subtracted once (null `lv` skipped). Per place it is computed once and divided by the number of sites plus one, so two sites on one parameter ask for less than the whole. Every amount stays an argument that Silicon checks; the loop rows are invariants, checked at entry and at the end of the body.
- Two member sites of one parameter, two parameters, one pointer passed twice (`c01`, `e01`); `owns(p->m)`, `owns(p->i)`, `owns(*p)`, `reads(*p)` of the caller (`c02`, `c05`, `j02`); a member of a member and `&p->i` (`c05`); a guarded atom and recursion (`e02`); a structure, an array and a scalar block held together (`j01`); the parameter equal to the block (`d03`). Correct claims verify, wrong values fail, `check(0)` behind every lend fails.
- A member array's element cannot be written as an atom on `p->a[1]` (refused, first form of `c05`).
- A callee that keeps the share: reported in every form (`c01`, `c03`, `c04`, `d04`, `e01`, `j02`, `m01`, `q01`).
- Loops: a store after a lend, `break`, `continue`, an early `return`, nested loops, a loop without its own clause (`d01`, `d02`, `m02`): the old value is not kept, `check(0)` fails.
**2. Splits:** an empty `if` each, no fact [read]. `in_global_block` only skips a split. `&M.x`, `&marr[i]` with a symbolic index, `b ? &marr[i] : &marr[0]`, `&local.x`, a pointer from a call (`q01`, `d04`, `k02`): right values, stores after a keeper are `permission`.
**3. Encoder**
- Early read: the leaf is right for `int`, `long`, `short`, `unsigned`, `unsigned char`, `bool`, arrays, nested structures, omitted and designated members, `{}`; two structures of one name in two namespaces; a chain R reads Q reads P with only R asserted; an `extern` declaration first; a header (`a01` to `a07`, `r01`, `r02`). `a01`, `a04`, `a07`, `r01`, `i05` also pass as plain `assert`s under g++-16.
- Read twice or in the wrong order: no. `read_early_` is set before the read and `resolve_global_inits` skips it; a structure not read yet is refused, never a default value (`h02`, `m03`); a refused initializer is reported once (`h01`).
- The escape rule is the same with and without the early read (`a03` / `a03n`, `h05` / `h06`): the target of an exposed structure's pointer stays unknown.
- Folded function member: the right leaf among members of one name, nested, null, shadowed by a local or a `static` local, in C and C++ (`b01`, `g01`, `k04`, `k05`, `i05`, `k01`); a call through it checks that function type's contract, a null one is `null-dereference` (`b02`, `g02`); a function that does not meet the member's type is `function-type`.
- Conversion sites: 16 forms with another type and 9 with a cast, in each language: refused where the type differs, or the contract is checked (`b10` to `b25`, `n1` to `n9`).
- A loop invariant and a `check` over `T.f` are read, and wrong ones fail (`g05`, `g08`).
- In C a `requires` or `ensures` over `T.f` is accepted (record 0078 item 5 lets a contract read `g.x`): the wrong ones fail, and a caller with another function gets `precondition` (`g10`, `g11`, `g13`); g2a gives the same for `g11` and `g12`.
**4. Proofs**
- The orchestrator's finished regeneration with g2b (`pg2b/vpr`) against the base's Viper (`base/vpr`): 34478 files, **0 differ**; 38 vlibc fixture files are missing from that run (its `rc=1`) and still need their own pass with g2b.
- Self-test: the base's 10994 files, 0 missing, **0 differ**; 5615 / 1792, 0 problems (its log).
- Silicon over the 18 `cstg_lendp_*` cases: each as its `expect:` line.
- Refusals: the 133 runs of the `rejected` `const_stat_*` tests, g2a against g2b: exit code, tag and line the same in all.
- What the two reports compared: edg-backend-c, two binaries that differ in `encode.cpp.o` alone, over `gl2-wt/tests`; il-analyst-l-c, its binary against the base's Viper. Both sound; the pg2b run covers the two together.

## Not reached, not determined
- The 6174 base refusals with the final g2b: not rerun by me (edg-backend-c's log says 0 differ, with its own binary). To settle: the rejection run of the proof beside me.
- `run_tests.py`, `check.sh`, the lint, times, two translation units: not run.
- The listed exit 3 forms (`f09b`, `f33`, `f30`, `f32`): not repeated.
- The EDG configuration: no build or EDG file is in the diff; `--dump_configuration` not rerun.
