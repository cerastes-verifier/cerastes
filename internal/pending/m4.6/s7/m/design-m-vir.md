# Part M in the VIR and the lowering (record 0075 item 17): design (il-analyst-m, phase 1)

Design only: nothing under `src/` was edited. `W` = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6`, `S` = `$W/build/m4.6/s7`.
[R] = read in code or produced by a command this session (file:line, or the probe file); [I] = inferred. Line numbers are the tip's
(`506c145d`). Probes: `$S/il-analyst-m/p1` (non-entry functions through the frozen base binary, Viper only or one Silicon run), `p2` (hand edits of
S61 (e)'s fixture, one Silicon run each, `p2/run.sh`), `p3` (what the base does today). Read first: record 0075 item 17 (`internal/decisions/0075-chars-and-strings.md:715-746`),
S61 (e) (`internal/pending/m4.6/s1/s61/fixtures/s61_e_main_argvlive.vpr`, `gen_e.py`), `$S/design-m-encoder.md`, `$S/design-m-lint.md`.

## 0. Outcome in six lines

1. The entry holds `argv[0 .. argc]` as **the same read-range place every function holds from a `requires reads_range(argv, argc + 1)`**: the encoder gives the
   entry's VIR function one synthetic `requires` clause (a `ReadsRange` atom over `Formal(1)`, count `argc + 1`, amount number 0) through one new Builder call;
   `contract_atoms` (`vir.h:1486`, used by check and lowering alike, `lower.cpp:8583`) then yields the site, and reads, loop places, quantifiers and calls apply
   unchanged. The entry prints **no** `requires` row (`program_start`'s `ensures` are its precondition) and **no** ghost amount formal: the amount is a Perm
   **local** `amt_0` assigned `write / 2` right after the call. [R: spikes v1, v2, v6 below verify; p1 shows the generic lowering writes the fixture's loop text.]
2. `program_start(p_argc__0: Int, p_argv__1: Ref)` has 13 `ensures` rows after every other row; `ARGV_LIVE` is stated in row 13 only. The
   `ARGV_LIVE(b: Block): Bool` line is the first function line after `lvloc` in the prelude, printed only with this entry.
3. The disjunct `|| ARGV_LIVE(block_of(X))` is added at the **two** places that build the use row of a pointer (`ptr_use`, `lower.cpp:7427-7432`;
   `struct_ptr_uses`, `lower.cpp:19912-19916`), only in the entry's body of a program whose entry has the arguments (not "every method", not in `__wf`, not
   in any loop invariant). **Decision D1** below (scope of the use row).
4. **No loop invariant prints `ARGV_LIVE`** [R, spike v2: the S61 fixture without its line-81 invariant verifies; v3 without the disjunct fails]: the
   generic range-place invariants (`value == old[lh](value)`) carry it. So the lint's rule L-a has nothing to accept, and L-v/L-d become the generic rules over `amt_0`.
5. `check.cpp`'s backstop (`entry()`, line 1274) is replaced by a positive identification of the two entry forms (parameterless; `(int, char **)` with exactly the
   one synthetic clause).
6. Every other program's Viper and map stay byte-identical: every edit is under `prog_.entry_has_args()` (false for a parameterless or absent entry) and the proof
   is two diffs (section 2.4). Open decisions for the orchestrator: D1 (scope of the use row), D2 (an `ensures` of `main` that names `argv`), D3 (the atom is built by
   the Builder, which the encoder calls: not by lowering, with the reason).

## 1. `program_start`, the entry method, how the entry holds the range (brief item 1)

### 1.1 What the lowering does today [R]

- `has_start()` (`lower.cpp:13289`) is `!globals.empty() || has_literals()`; `program_start_method()` (`lower.cpp:1905`) returns at once without it, and the entry
  calls `program_start` only `if (&f == prog_.entry() && has_start())` (`lower.cpp:33311`), with no arguments and as the method's first statement; `program_start`
  has no formals. The call is pushed before the parameter copies (`lower.cpp:33323-33340`: copies after).
- The entry has no `requires`: `check.cpp:1274-1297` errors on any parameter and on any `requires`/`decreases`; the lint pins the same.
- A `main(int, char **)` is an ordinary function in the base and fails at its first `argv` use (probe `p3/t1_helper.c`, `t2_global.c`, `t3_incr.c`, `t4_loop.c` on
  `$S/frozen/base/cerastes`: `lifetime: uses argv after the object it points to may have ended`, `null-dereference`, `permission`).

### 1.2 The VIR the encoder builds (the split with `design-m-encoder.md` section 3)

- Two ordinary parameters `argc` (the program's plain `int`) and `argv` (`ptr(ptr(c))`, `c` the 8-bit signed integer type: the cell field is `ptr_schar`), from
  `function_of`; no marker, no `restrict`; `Program::set_entry(&f)` as today.
- **One new Builder call, made by the encoder after the parameters exist and before `set_entry`:**
  `void Builder::give_entry_args(Function& entry, SrcLoc loc)` (new, `vir.h`/`vir.cpp`). It builds `argc = formal(entry, 0)` (c_text from the parameter's name, or `"argc"`),
  `argv = formal(entry, 1)`, `count = binary(Add, argc, int_const(<argc's type>, "1"))`, `atom = range_atom(AtomKind::ReadsRange, argv, count, 0, loc)` and appends
  `Clause {atom, loc}` to `entry.requires_` (nothing else is touched). It throws `std::logic_error` if `entry.params.size() != 2` or `entry.requires_` is not empty (one
  constructor, positive identification; an ill-typed entry for the rejection cases is built by hand in the self-test without this call). `Program` gains
  `bool entry_has_args() const { return entry_ != nullptr && !entry_->params.empty(); }` (`vir.h`, beside `entry()` at line 1394).
- **D3: why the Builder and not lowering** (answers `design-m-encoder.md` 3, "Recommendation", which prefers lowering). `lower_program` takes `const Program&`
  (`lower.h:84`), so lowering cannot create an `Expr`; and every consumer that must see the place (`contract_atoms`, `check.cpp`'s atom rules, `atoms_of`
  `lower.cpp:8583`, `entry_range_places` `14424`, `range_places` `24757`, the loop places, the wf method) reads `f.requires_`. A site made by lowering would be a
  second, hand-fed list beside it. The reasons (a) to (c) of that recommendation are kept by other means: (a) a user `ensures reads_range(argv, ..)` is refused
  because `check.cpp` refuses every `ensures` atom of the entry (section 5); (b) the rows of the entry are still stated in one place: `program_start`'s 13 rows come from
  one builder (`argv_start_rows`, below), the clause only carries the place and prints nothing as a method `requires`; (c) unchanged.

### 1.3 `program_start`

- Emitted when `has_start() || prog_.entry_has_args()` (change `has_start()` itself: it is used only at 1907 and 33311 [R: `grep has_start()`]).
  `out_.memory = true`, and a new `out_.argv_live = true` (section 4).
- Head: `method program_start(<A>: Int, <V>: Ref)` with `A`, `V` the entry's own formal names (`param_vars(entry, 0)[0].name`, `param_vars(entry, 1)[0].name`:
  `p_argc__0`, `p_argv__1`; an unnamed form gets the encoder's `arg1`/`arg2` names). `m.formals` gets the two `LVar`s. The existing code before them is unchanged: the trusted
  reason (extended: `... ; and the entry's arguments: 0 <= argc, a read share of argv[0 .. argc] at write / 2 with its flags and liveness, argv[argc] == NULL, every argv[i] below argc non-null and its block ARGV_LIVE (record 0075 item 17)`),
  `decreases_assumed`, the globals' tags. `global_fact_clauses()` is empty without globals (`lower.cpp:13663`) so `prog_.globals().front()` (line 1966) is not reached [R].
- **Rows, in this order, after every other row (the last rows, directly before `decreases _`; lint ALIGN 3)** from one new builder `argv_start_rows(A, V)` next to
  `literal_group_rows` (`lower.cpp:13378`); each its own clause through the existing `clause(expr, at, what)` lambda (`lower.cpp:1951`) with `at` = the entry's `loc`,
  `what` = ``"the arguments of `main`"``. With `C(k) = loc(block_of(V), k).v_ptr_schar` and `W(k) = forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + (A + 1)))) ==>`
  (the text is S61's, `s61_e_main_argvlive.vpr:36-48`, byte for byte, which `design-m-lint.md` section 3 P2 pins):
  ```
   1 ((-2147483648) <= A) && (A <= 2147483647)
   2 0 <= A
   3 V != null
   4 (V == null) || (((V == loc(block_of(V), offset_of(V))) && (0 <= offset_of(V))) && (offset_of(V) <= len(block_of(V))))
   5 (offset_of(V) + (A + 1)) <= len(block_of(V))
   6 W(k) acc(C(k), write / 2)
   7 W(k) acc(loc(block_of(V), k).d_ptr_schar, write / 2)
   8 W(k) loc(block_of(V), k).d_ptr_schar
   9 W(k) ((C(k) == null) || (((C(k) == loc(block_of(C(k)), offset_of(C(k)))) && (0 <= offset_of(C(k)))) && (offset_of(C(k)) <= len(block_of(C(k))))))
  10 acc(lvloc(block_of(V)).lv, write / 2)
  11 loc(block_of(V), offset_of(V) + A).v_ptr_schar == null
  12 forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + A))) ==> C(k) != null
  13 forall k: Int :: { loc(block_of(V), k) } ((offset_of(V) <= k) && (k < (offset_of(V) + A))) ==> ARGV_LIVE(block_of(C(k)))
  ```
  Row 1 is `range_check(A, int)`, row 4 `wf_expr(V, &type)` (the builders the other rows use: `lower.cpp:33108`, `wf_expr`); rows 6 to 9 are the quantified rows the atom's
  own `requires` rows use (`count.vpr:26-31`, built by the same `forall_`/`acc` helpers, trigger `{ loc(block_of(V), k) }`), with the amount `write / 2` (`low::perm_div(low::write_perm(), 2)`)
  where the atom's rows have `amt_0`. Cell field: `use_cell_type(char *)` = `ptr_schar` (`v_ptr_schar: Ref`, `d_ptr_schar: Bool` are registered in `out_.cell_types` by that call: the builder must make it so a
  program that never reads `argv[i]` still declares them). The `0 <= A + 1` row of the generic atom (`count.vpr:21`) is not stated: S61 verified without it.
- Row 13 is the **only** `ARGV_LIVE` in any `ensures`. The shares are the literal `write / 2`: no program can write `argv` (a cell needs `write`; a cell may also lie in a literal's group at
  `write / (L + 1)`: section 3.6, a note for the auditor).

### 1.4 The entry method

- Formals: `p_argc__0: Int, p_argv__1: Ref` (`param_vars`, lines 33054-33061), nothing else: **no ghost amount formal** (`for k < fa.nreq`, lines 33066-33069, is skipped for the entry: its `nreq` is 1 and its one amount
  is the local below). `returns (res: Int)` and the `ensures` range of `res` as today.
- **No `requires` rows** (the entry keeps the lint's "no `requires`"): skipped for the entry: the parameter type ranges (33092-33122), `amount_bounds` (33129-33132), the pointer WF rows (33133-33143), and the
  user-clause loop (33153-33163; its one clause is the synthetic atom). Every one of those facts is a row of `program_start`'s `ensures` (rows 1, 4, 5 to 10).
- Body, in this order: `program_start(<A>, <V>)` as the first statement (as today, the existing `low::LStmt::Kind::Call` at 33311-33320 gains `args`
  `{var(A), var(V)}`), then `amt_0 := write / 2` (`fn_.snapshots.push_back(LVar {amount_name(0), Perm})` and `assign(m.body, amount_name(0), low::perm_div(low::write_perm(), 2))`),
  then the parameters' local copies, the array-global locals and the rest as today. [lint ALIGN 4 and 6]
- **How the entry holds `argv[0 .. argc]` afterwards.** The synthetic clause is a requires site: `atoms_of(entry)` has `nreq == 1`, site 0 = `ReadsRange` over `Formal(1)`,
  count `argc + 1`. Everything generic then follows from that site and from `amt_0`:
  `entry_range_places` (`14424`) and `range_places` (`24757`; `rp.amount = var(amount_name(0))` at 24791/24838) give the loop places, `entry_snapshots` the `kl_p_argv__1__0` snapshot of the liveness cell, the loop writes the
  entry/back-edge rows and the invariants. [R: `p1/count.c` (a non-entry function with `requires reads_range(argv, argc + 1)` and a counting loop) lowered by the frozen base gives, line for line, S61's loop
  text with `amt_0` for `write / 2`: `p1/count.vpr:46-75` against `s61_e_main_argvlive.vpr:70-107`, minus the `ARGV_LIVE` invariant.]
- **The user's `ensures` on `main`** (as today: scalar clauses over `argc`, globals and the result): lowered as today; the entry's wf method is emitted only when the user wrote an `ensures` or `decreases`
  (as today: change `wf_method`'s selector at 990-994 so the synthetic clause alone does not select it), and in that method the requires clause that is the entry's synthetic atom is skipped (`go` at 35482:
  its obligations are the overflow of `argc + 1`, which the base reports in the wf method: probe `p1/after_call.c:4` `overflow: signed int addition may overflow`); the entry's `ensures` never names
  `argv` (section 5, D2), so the atom is not needed as a hypothesis there. The wf method keeps `amt_0: Perm` among its formals and its `requires none < amt_0 < write` (generic, harmless).

### 1.5 Spikes that the shape verifies [R; Silicon 4 s each, `p2/run.sh`, `p2/*.out`]

| file | what | result |
|---|---|---|
| `p2/v0.vpr` | S61's fixture `s61_e_main_argvlive.vpr`, control | `Silicon finished verification successfully in 3.59s` |
| `p2/v1.vpr` | v0 with `var amt_0: Perm` and `amt_0 := write / 2` after `program_start(...)`, every `write / 2` of the method body (loop invariants, entry/back-edge asserts) written `amt_0` | verifies, 3.73 s |
| `p2/v2.vpr` | v1 without the loop's `ARGV_LIVE` invariant (S61 line 81) | verifies, 3.64 s |
| `p2/v3.vpr` | v2 without `|| ARGV_LIVE(block_of(t__0))` in the load row | `Assert might fail. Assertion t__0 != null ==> perm(lvloc(block_of(t__0)).lv) > none` (the disjunct is what makes it hold) |
| `p2/v4.vpr` | v2 + `assert perm(argv[0] cell) == write` | `Assert might fail` (nothing grants write) |
| `p2/v6.vpr` | v2 + a call, before the loop, of a helper that holds `reads_range(argv, argc + 1)` (count.c's method, lent `write / 4`) | `main` verifies (errors only inside the helper: its load row and its loop, which is item 4's fail-closed) |

## 2. Every site of the load row, and byte-identity (brief item 2)

### 2.1 The sites [R]

The use row of a pointer is built in two places only, each beside the existing global-block disjunct (decision 0041 item 6):

| site | function | line | the row |
|---|---|---|---|
| S1 | `ptr_use` | `lower.cpp:7427-7440` | `live = perm(lvloc(block_of(v.e)).lv) > none`, `|| global_live_disjunct(v.e)` at 7429, then (`with_wf`) `!( !live || !WF)`, then `obl(... implies(v.e != null, live) ...)` category `lifetime` |
| S2 | `struct_ptr_uses` | `lower.cpp:19911-19925` | the same per pointer leaf of a struct value, same disjunct at 19913 |

`global_live_disjunct` has exactly these two callers [R: `grep -n global_live_disjunct` gives 7429, 13676 (definition), 19913]. `ptr_use` is called from 7485, 7486, 7520, 7521 (`==`/`!=`
operands), 16184 (struct store), 16376 and 16995 (a store of a pointer, `with_wf`), 16724, 17061 (an element address's base), 17180, 17407-17408, 19300 and 19306 (call arguments),
20156 (a pointer copy), 20205 (a discarded pointer value), 21348 and 21353 [R: `grep -n "ptr_use("`]: every one passes through S1/S2, so two edits cover every use row.

New helper beside `global_live_disjunct`:
```
E argv_live_disjunct(const E& p)   // null unless the function being lowered is the entry of a program whose entry has the arguments
{
    if (fn_.f == nullptr || fn_.f != prog_.entry() || !prog_.entry_has_args()) { return E(); }
    out_.argv_live = true;
    return low::dom("ARGV_LIVE", {block_of(p)});
}
```
and in S1 and S2, after the global disjunct: `if (const E a = argv_live_disjunct(x)) { live = low::bin(low::BinOp::Or, live, a); }` (x = `v.e`, `v.leaves[i]`).
The order is `perm > none`, the globals' disjuncts, `ARGV_LIVE`: `design-m-lint.md` ALIGN 7.

The other rows that name a block's liveness take no disjunct and **must not**: `array_scope_exit` (`6133-6336`: `== write`), the quantified/applied-pointer liveness (`14651-14653`, `34821-34824`: `live_perm(base) > none`,
category `lifetime`, a pointer parameter's base), the atom roots and amounts of a call (`18369`, `18402`, `18660`, `18695`, `19063`), `free`/`deallocates` (`4146`, `10376`, `10551`, `11067`), `kl` snapshots
(`28454`, `28594`, `29309`-`29315`, `29387`). [R: `grep -n "live_perm("` lists them; none takes a disjunct and none will.]

### 2.2 **D1: the scope of the use row (a decision for the orchestrator)**

Item 17 says "the load row of a loaded pointer". In the lowering the row is the **use row of a pointer value** and cannot tell a loaded value from a local that holds one (`ptr_use`'s operand is any expression).
Two readings:
- **Wide (my design):** the disjunct is in every use row of the entry's body. `char *s = argv[0]; if (s != NULL)` and `argv[0][0]` pass their use row.
  Sound by the same argument (item 17's: the argument is about the block: `ARGV_LIVE(block_of(X))` is provable only for the blocks of the argument strings, whichever pointer reaches it).
- **Narrow:** only when the operand node is itself a load (a `Deref` of a pointer cell). Then `s = argv[0]; s != NULL` fails `lifetime` at `s`, a surprise, still fail closed.
Consequence for the pins: with the wide reading the use row of `argv[0][0]` passes, so the program fails at **two** rows, `out-of-bounds` and `permission` (the test-mutator's pre-registration);
with the narrow one a third, `lifetime`, at the same line (`design-m-encoder.md` 4 (f), S61's `_read_fail` header). **Recommendation: wide.** If the orchestrator says narrow, S1/S2 test `operand.kind == Expr::Kind::Deref` and the lint rule B3 stays.

### 2.3 Where `ARGV_LIVE` is not printed (every other program)

`argv_live_disjunct` returns null, `out_.argv_live` stays false, the prelude prints no line, `program_start` is as today. Nothing else in the lowering mentions the word.

### 2.4 How byte-identity is proved

1. Structure: every new branch is guarded by `prog_.entry_has_args()` (a parameterless entry, or none, is false) or by a field only that branch sets (`LProgram::argv_live`, default false; the prelude's new
   parameter, default false). The self-test's existing cases contain no `main` with parameters [R: `set_entry` is called at 162 sites of `selftest_cases*.inc`; the 172 `k.fn("main", ...)` lines name no parameter (`grep -n 'fn("main"' src/viper/selftest*.inc | grep '{{'` is empty); the only `main` with parameters is `selftest.cpp:1848`, the binary's own].
2. VIR self-test: run `build/cerastes-vir-selftest <dirA>` from `$S/frozen/base` and `<dirB>` from the new build (directory first, never `--help`), `diff -r dirA dirB`: the existing cases' `.vpr` and `.vpr.map` are identical, only `ma_*` files are new.
3. Corpus: `scripts/regen_vpr.py --out <dir>` on the new binaries over the whole suite, compared with `$S/base`'s outputs by `scripts/vprdiff.py` (empty), `.c` and `.cpp`, both modes (as `design-m-encoder.md` 6).
4. `scripts/lint_viper.py` over both (`CERASTES_JOBS=1`) and `scripts/format.sh --check`.

## 3. Every consumer of "this pointer's block is live" (brief item 3)

What the disjunct changes: one **assert** (`lifetime`), in the entry's body. An `assert` leaves Silicon's state unchanged: the row proves nothing the later rows can use. A consumer is therefore a rule that
asks for the liveness of the same block again, or a fact the program keeps. Each, with why it stays sound for an argument string's block (no permission to `lvloc(b).lv` or to any cell of `b` is held):

| consumer | reads | for an argument string's block |
|---|---|---|
| a read `*t`, `t[i]`, `t->m` (`deref`, `lower.cpp:7287-7365`) | `may_read`: `perm(cell.v_T) > none`, "also the liveness check of this use, 0028 item 3a" (`7287`) | fails `permission` (no chunk): S61 `s61_e_main_argvlive_read_fail.vpr`; also a bound row `out-of-bounds` (`len(block_of(t))` is unknown) |
| a store through `t` | `perm(cell.v_T) == write` (and the flag) | fails `permission`: even `argv`'s own cells hold only `write / 2` (spike v4) |
| `free(t)`, a `deallocates` call, an owning atom | `perm(lvloc(block_of(t)).lv) == write` (`10551`, `11067`, `4146`) and the token | fails `invalid-free`/`permission`: the liveness cell is held at no amount |
| a call that takes an atom on `t` or a range from it (`18369`, `18402`, `18660`, `18695`, `19063`) | `perm(lvloc(block_of(root)).lv) > none` / `>= total` | fails `permission` at the call; passing `t` as a plain pointer value is allowed (its use row passes) and the callee, which has no `ARGV_LIVE` fact, fails its own use row `lifetime` on its first use of it (section 4) |
| a string atom on `t` | the encoder's string-root rule (item 6): "a loaded or computed pointer" is refused at the C line | unchanged: `strlen(argv[1])` is refused with the `string` tag [R, `design-m-encoder.md` 4 (e)] |
| a pointer compare `t == u`, `t != NULL` | the use row only (this one) | passes for an argument string: the compare is of values; for any other block the disjunct is not provable |
| the loop frame (`kl` snapshots, `old[lh]` rows) | `perm(lvloc(block_of(argv)).lv)` of `argv`'s own block | unchanged: they name `argv`'s array block, which the entry holds |
| `WF(v)` of a stored pointer (`with_wf`) | `offset_of`/`len` (pure) | unchanged; rows 4 and 9 of `program_start` give it for `argv` and each `argv[i]` |
| a global-block disjunct (`lvloc(block_of(t)) == lvloc(GB_g()))`) | pure equality | unchanged; independent |

Why no rule can **derive** liveness from the disjunct. `ARGV_LIVE` has no axiom and no body; the only source of `ARGV_LIVE(b)` is row 13, which Silicon inhales at the one call of `program_start`. Row 13 is about the **values**
`C(k)` of the array cells in their state at that call; the entry carries the values through the loop by the generic invariant `C(k) == old[lh](C(k))` (spike v2) and through a lending call because the call lends less than it holds (spike v6, `p1/after_call.c`:
the value survived the call). A value that is overwritten changes `C(k)`: but the cells hold `write / 2`, so no program can write them. A pointer `x` for which Silicon proves `ARGV_LIVE(block_of(x))` is either one of the `C(k)` or a value
equal to one in the branch where the proof is made. A dead local, a freed heap block or a `static` that ended can be proved to equal an argument pointer only in a branch the real execution cannot take (their own use row, at the `==`, is
evaluated first and fails: the first use of a pointer to a dead object fails `lifetime` before any equality with `argv[i]` is available).

3.1 `argv` passed to a helper that loads `argv[i]`. Today (base): the helper is any function: its load of `argv[0]` fails `lifetime` (`p3/t1_helper.c:4`) and `main` itself fails at its first `argv` use
(`t1_helper.c:8`). After: the call passes `argv` (a pointer value: its use row `perm(lvloc(block_of(argv)).lv) > none` holds from the entry's `write / 2`) and, if the helper holds `reads_range(argv, n)`, the call verifies
(the entry lends from the place: spike v6, `p1/after_call.vpr`). The helper's load `argv[0] != NULL` still fails its use row, category `lifetime`, because the helper has no `ARGV_LIVE` fact and the disjunct is printed in the entry's body only [R: v6's two errors are inside
the helper at its load row `t__0 != null ==> perm(lvloc(block_of(t__0)).lv) > none` and its loop]. Cost, not a hole: a helper cannot even compare `argv[i]` to `NULL`; the way around is to do it in `main`. Fail closed.
3.2 `argv[i]` stored in a global or a structure, reloaded elsewhere. Today: `main` fails at the load of `argv[0]` (`t2_global.c`); a pointer reloaded in a function fails `lifetime` as for any pointer to an object nothing holds. After: in `main` the store passes
(the use row passes, `with_wf` also), and a reload in `main` before anything else writes the global passes (the global's value is the stored one, so `ARGV_LIVE` still follows); a reload in another function fails its use row, `lifetime` (no fact); a reload in `main` after a call that
may have written the global (a callee that owns it) fails: the value is unknown.
3.3 `argv++` then `argv[0]`. Today: `lifetime` and `null-dereference` at `argv++` (`t3_incr.c:4`). After: `argv++` is `v_argv := v_argv + 1` (its use row passes); `argv[0]` then reads cell `off + 1` of the held range `[off, off + argc + 1)`; with `argc > 0` it verifies
(the cell's value is `argv[1]`: `ARGV_LIVE` below `argc`, `null` at `argc`) [I: by the same rows; test-mutator's `main_args_step.c` is the check]; without `argc > 0` the cell may be out of the range: `out-of-bounds`/`permission`. A *loop* that assigns `argv` in its body does not carry the place
(`assigned_params`, `decision 0038 item 3`) and fails at its first read: fail closed, a generic limit of every parameter place.
3.4 `argc`, `argv` copies. `argc--` and `argv++` assign the entry's local copies, never the formals; the range place is the formal's (the "entry value", `14419`: "the formal never moves").
3.5 A callee given `argv`, whether or not it holds the atom, never holds `ARGV_LIVE`: no `requires` may state it (the encoder, check.cpp and the lint refuse the word anywhere but row 13), the disjunct is printed in no other method.
3.6 **Note for Audit M (aliasing of the argument array with a string literal).** The literal item's argument (`lower.cpp:13302-13305`) says a cell is covered by at most `L` literal groups, `L / (L + 1) < write`, so a store row is never provable.
An entry with the arguments adds one more group of `write / 2` on the cells of `argv`; if a model aliases a literal's cell with an `argv` cell the sum is `1/2 + 1/(L+1)`, which is `write` for `L = 1` and over `write` (the model is pruned) for `L >= 2`. Aliasing is never **provable** (nothing forces
two unconstrained blocks equal), so the store row, which needs `write` in every model, is not provable either, and the argument "no program can write" stands; but the record's inequality no longer covers a unit with literals and this entry. A case in the self-test (`ma_lit_*`) exercises a unit with both.

## 4. Every place `ARGV_LIVE` may be printed (brief item 4)

1. The prelude: one line `  function ARGV_LIVE(b: Block): Bool` in `domain Block`, the **first function line after `lvloc`** (before any `unique function GB_` and `function LIT_<k>`: `design-m-lint.md` ALIGN 1), printed iff `LProgram::argv_live`. Mechanically: `memory_prelude_text`
   (`src/viper/prelude.cpp:231-236`, `prelude.h`) gains a defaulted last parameter `bool argv_live = false`; the `gb` text it builds for the `@GLOBALS@` slot starts with the line when set; `emit.cpp:616` passes `program.argv_live`; `lowered.h:383` gets `bool argv_live {false};`.
2. `program_start`'s `ensures`, row 13 only.
3. The use rows in **the entry's body** (S1, S2): `assert (X != null) ==> (((perm(lvloc(block_of(X)).lv) > none) || <globals>) || ARGV_LIVE(block_of(X)))` and its `with_wf` form.
4. Nowhere else: not in a loop invariant (spike v2), not in `__wf` (a contract has no heap: `ptr_use` returns at `cmode_ != CMode::None`, line 7408), not in any other method (`argv_live_disjunct` is null there), not in a `requires`, a function, a predicate, a ghost domain.
   `design-m-lint.md`'s rule L-a (the invariant) is moot: no entry loop prints it; rule L-v/L-d (`write / 2` amounts) vanish because the invariants name `amt_0` (see 4.1); rule B's B3 ("loaded pointer only") drops under D1's wide reading; rules D, P, S, E stand.

4.1 Answers to the lint design's alignments (so the lint-owner can fix its builders):
ALIGN 1 the declaration is directly after `function lvloc(b: Block): Ref`, before any `GB_`/`LIT_` line. ALIGN 2 the formals are the entry's own (`p_argc__0`, `p_argv__1`; an unnamed `main` gets whatever `param_vars` names it: `design-m-encoder.md` 1 says `arg1`/`arg2`). ALIGN 3 the 13 rows are the last rows of `program_start`.
ALIGN 4 the entry's body: `var` lines, then the call as the first statement, then `amt_0 := write / 2` as the second, then the copies `v_argc := p_argc`, `v_argv := p_argv`: the lint must read `amt_0 := write / 2` as the one statement between them [the call is first as today, `lower.cpp:33311`].
ALIGN 5 the entry's body only (stricter than every method). ALIGN 6 the loop invariants and the loop-entry/back-edge asserts name **`amt_0`**, a `Perm` local declared `var amt_0: Perm` and assigned once, exactly `write / 2`, right after the call; there is no literal `write / 2` in any entry loop
(`p2/v1.vpr`). ALIGN 7 `((perm > none) || <globals>) || ARGV_LIVE(..)`. ALIGN 8 any pointer operand `X` as `ptr_use` prints it (a temporary `t__n`, a local `v_x`, or a compound `loc(..).v_ptr_schar`): read the emitted files.
The one thing the base lint must learn that it did not need before: a method-**local** `Perm` named `amt_<k>` that is the amount of a place (the base knows `amt_<k>` as a formal with `requires none < amt_k && amt_k < write`); if that is costly, the alternative (same Viper, literal `write / 2`) is a substitution at the 9 `low::var(amount_name(..))`
sites (`lower.cpp:12332, 12392, 12400, 12614, 13000, 18685, 18726, 24791, 24838`), and I would do it in the code phase if the lint-owner asks: say so before the go file.

## 5. The backstop in `check.cpp` (brief item 5)

`entry()` (`check.cpp:1274-1297`) today errors on any parameter, any `requires` or `decreases`. After, positive identification; every failure `err(m->loc, ...)` (an internal inconsistency, never a user diagnostic: the encoder refuses first):
- the entry is in the program and has a body (as today for the first; add `body != nullptr`);
- **no parameters:** as today (`requires_`, `decreases_` empty) and no atom with the shape of the clause below anywhere in it;
- **two parameters:** `params[0].type` is an `Int` type with `bits == prog_.c_int_bits()`, signed, not an enumeration, not `bool`; `params[1].type` is a pointer to a pointer to an 8-bit signed non-enumeration integer; every parameter has `init == None`, `!not_invalidating`,
  `!is_restrict` (a pointer parameter's pointee is never a struct, array or sequence);
- exactly **one** `requires_` clause and it is the clause `Builder::give_entry_args` builds, checked field by field: `kind == Atom`, `atom == ReadsRange`, `a` a `Formal` of index 1, `b` a `Binary(Add)` of `Formal 0` and a constant `1`, `c == nullptr`, `amount == 0`, no `string_atom`,
  `!implicit_atom`, the clause's `expr` is the atom itself (no guard);
- `decreases_` empty; `ensures_` holds **no atom** (no `contract_atoms` site with `in_ensures`; D3's (a): the encoder's `k05`/partner rule is not what stops it, this is) and **does not mention `Formal(1)`** (D2 below); the entry is not `noreturn`, `lemma`, `pure`, `predicate`, trusted;
- a program whose entry has parameters and whose literal/global tables are as today (no new rule).
The error texts say what the rule is: ``the entry function 'main' has parameters other than `int argc, char **argv`, or does not hold the one `reads_range(argv, argc + 1)` clause (record 0075 item 17)``.
The rest of check.cpp is unchanged: the three other mentions of the entry (`3427` implicit atoms, `5223`/`8575`, `8743` string atoms, `9025` read-only blocks) already refuse what they refuse for the entry.
**D2 (a form the plan does not list):** an `ensures` of `main` that names `argv` (`ensures argv[0] != NULL`, a read of the array in the entry's postcondition) is refused at its C line, pinned, home M8, a deviation to report. The reason: the wf method and the return-time lowering of a contract read through
the synthetic place are untested ground, and nothing in item 17 asks for them. The encoder refuses it in `check_main_parameters` or `contract_on_main`'s neighbour (edg-backend-m, text theirs); check.cpp refuses it as the backstop. An `ensures` over `argc` and the result stays as today.
The lowering's own guard for an unchecked program (`Raw` cases): `entry_args_form()` returns the two formals only when the shape above holds; otherwise `internal_error(entry->loc, "the entry function with parameters reached lowering without the one reads_range clause (record 0075 item 17)")` and the entry is lowered as a parameterless one's would be skipped.

## 6. The VIR self-test (brief item 6)

New file `src/viper/selftest_cases71.inc` (**the orchestrator registers it with `git add -N`**), `define_ma_cases()` called after `define_hc_cases()` (`selftest.cpp:2045`), `#include "selftest_cases71.inc"` after line 1596. Names `ma_*` (lowering) and `marej_*` (check). Kit builders exist for everything
(`Kit::fn`, `k.local`, `k.deref`, `k.b.elem_addr`, `k.chk`, `k.fail`, `k.vac_tail`, `set_entry`: `selftest_cases30.inc:3317-3325`, `selftest_cases70.inc`); the type of `argv` is `k.ptr(k.ptr(k.i8))`. Expected categories are [I] until the first run; a case's expectation may be corrected after its first run with the reason in its comment (rule 12).

Verify cases (each ends with `check(false)`-free `return 0;`, plus the vacuity twin):
- `ma_plain`: `int main(int argc, char **argv) { check(0 <= argc); check(argv != NULL); check(argv[argc] == NULL); return 0; }`: the entry with no global, no loop. Exercises rows 1 to 12 and a use row on a loaded pointer that is null (`t == null`).
- `ma_load`: `if (argc > 0) { char *s = argv[0]; check(s != NULL); }`: the use row `s != NULL ==> (... || ARGV_LIVE(block_of(s)))` (D1 wide); a text check that the emitted Viper has the `|| ARGV_LIVE(` disjunct exactly there.
- `ma_loop`: S61 (e)'s loop (count non-null `argv[i]`, invariant `0 <= i <= argc && count == i`, `decreases argc - i`, `check(count == argc)`).
- `ma_global`: a global `int g = 3` and `main(argc, argv)` with the loop of `ma_loop` and `check(g == 3)`: `program_start` with the global's rows then the 13.
- `ma_global_load`: a global `char *p` (unknown), `main`: `if (argc > 0) { p = argv[0]; check(p != NULL); }`: D1 wide plus the global disjunct together (ALIGN 7's order).
- `ma_lit`: a literal `"x"` and the loop: both groups, the 13 rows after the literal's group; the entry's loop carries the literal group and the argv place (section 3.6).
- `ma_call_range`: `int sum(int n, char **p) requires 0 <= n && n < 100 && reads_range(p, n + 1) ensures reads_range(p, n + 1)` (no load), `main`: `if (argc < 100) { sum(argc, argv); }`: the entry lends from the held place (spike v6's shape without the helper's load).
- `ma_step`: `if (argc > 1) { argv++; check(argv[0] != NULL); }`.
- `ma_noargs_witness`: a parameterless `main` in a unit with a global `char *g` and a pointer compare `g != NULL`: the byte-identity witness: a text check that the emitted Viper has no `ARGV_LIVE`, no formal on `program_start` and no `amt_0`.

Twins (each fails at one row, the case's `k.fail`):
- `ma_store_fail` (`argv[0] = NULL` under `argc > 0`): `permission` at the store (the cell is held at `write / 2`).
- `ma_charread_fail` (`argc > 0`: `char c = argv[0][0]`): `out-of-bounds` and `permission` (two rows, D1 wide; with D1 narrow a third, `lifetime`).
- `ma_charwrite_fail` (`argv[0][0] = 'x'`): `out-of-bounds` and `permission`.
- `ma_oob_fail` (`char *s = argv[argc + 1]`): `overflow` (`argc + 1` may overflow: `program_start` gives `argc <= INT_MAX` only), `out-of-bounds` and `permission` [I: confirm the set at the first run].
- `ma_argc_pos_fail` (`check(0 < argc)`): the `check` fails (argc may be 0).
- `ma_nonnull_fail` (`check(argv[0] != NULL)` with no `argc > 0`): the `check` fails; its use row passes.
- `ma_helper_load_fail` (`main` calls `h(argc, argv)`, `h` holds `reads_range(argv, argc + 1)` and does `argv[0] != NULL`): the helper's use row fails `lifetime` (no `ARGV_LIVE` outside the entry); the call verifies. [R as spike v6]
- `ma_free_fail` (`free(argv[0])` with the heap views of the unit): `invalid-free`/`permission`.
- `ma_vac` (`check(false)` after the loop, `k.vac_tail`): fails at the check (the contract of `program_start` is satisfiable).

Rejection cases (`rc`, `check_program`): `marej_none` (the entry has parameters but no clause), `marej_extra_requires` (a user `requires` beside the clause), `marej_two_clauses`, `marej_amount` (the atom's amount 1), `marej_count` (count `argc`), `marej_owns_range`, `marej_guard` (the clause under `||`),
`marej_p0_long`, `marej_p0_bool`, `marej_p1_charptr` (`char *`), `marej_p1_intpp` (`int **`), `marej_p1_unsigned` (`unsigned char **`), `marej_third_param`, `marej_one_param`, `marej_marker` (`ref_to_uninit` on `argv`), `marej_restrict`, `marej_ensures_atom` (an `ensures reads_range(argv, argc + 1)`), `marej_ensures_argv`
(D2), `marej_decreases`, `marej_noreturn`. `ru` (raw lowering): `maru_unchecked` (a bad entry lowered with `skip_check`: the internal error text above, no crash). The text of a refusal is the one of section 5.

**What proves no existing case's output changes:** section 2.4 (1) to (4). The new cases are new file names; no existing case builds an entry with parameters.

## 7. The split with edg-backend-m, and mismatches [R: `design-m-encoder.md` read]

| point | edg-backend-m | this design | settle |
|---|---|---|---|
| who makes the synthetic atom | lowering (3, "Recommendation") | the encoder calls `Builder::give_entry_args(f, loc)` once, before `set_entry` (D3: `lower_program` takes `const Program&`; every consumer reads `requires_`) | **mismatch**, orchestrator: my section 1.2 stands unless an alternative that does not touch `requires_` is wanted; one encoder line |
| params | two ordinary params, `params[i].init == None`, no `restrict` | same | agree |
| `ensures` | scalar clauses over `argc` and the result; atom refused | same, and check.cpp also refuses an atom and any mention of `argv` (D2) | add D2's refusal to the encoder (`ensures` that names `argv`) |
| backstop list (5) | params 0 or 2, types, markers, `requires_`/`decreases_`, atom in `ensures_`, `noreturn`/lemma/pure, body | all of it, plus the one clause field by field | agree |
| `lifetime`/`permission` of the load row | the row is category `lifetime` (probe `main_args_pass_load.c`); `argv[0][0]` fails three rows in S61, two pre-registered | with D1 wide the use row of `argv[0][0]` passes, so **two** rows (`out-of-bounds`, `permission`): the pre-registration holds; record 0075 item 17's "(`permission`)" for a load row is loose (the row is `lifetime`) | test-mutator: keep two rows under D1 wide; `lifetime` is expected for a helper's load (twin `ma_helper_load_fail`) |
| a bodiless `main` with a foreign list | refused | no VIR effect (no entry) | agree |

## 8. Code phase, once `$S/go-m.md` exists

Files (mine): `src/vir/vir.h`, `src/vir/vir.cpp` (`Builder::give_entry_args`, `Program::entry_has_args`), `src/vir/check.cpp` (`entry()`), `src/vir/lower.cpp` (`has_start`, `program_start_method` + `argv_start_rows`, `function` (formals, requires skips, call args, `amt_0`), `wf_method` (selector and skip), `ptr_use`,
`struct_ptr_uses`, `argv_live_disjunct`), `src/vir/lowered.h` (`argv_live`), `src/viper/prelude.{h,cpp}`, `src/viper/emit.cpp:616`, `src/viper/selftest.cpp` (include, registration), new `src/viper/selftest_cases71.inc`. Build only through `flock $W/build/m4.6/build.lock cmake --build $W/build/cmake`.
Order: (1) vir.h/vir.cpp, check.cpp (so the self-test can build an entry), (2) the lowering and prelude, (3) the cases, (4) `scripts/format.sh --check`, the self-test directory diff of section 2.4, lint. Machine: one verifier run at a time; the 18 or so Silicon cases at 4 s each.
