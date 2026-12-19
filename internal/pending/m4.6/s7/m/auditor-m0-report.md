# Audit M0 (M4.6 session 7): pre-code read of Part M (record 0075 item 17)

Auditor: soundness-auditor, read-only. Start 03:44:56Z, report written about 04:03Z (inside the 40-minute box).
Verifier runs used: 3 of 3 (Silicon 4.41 s, 3.47 s, 2.76 s). No process of mine is left (`ps` checked after each run).
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6, S = $W/build/m4.6/s7,
SP = /tmp/claude-1000/s/069860729182/scratchpad/m0 (my files; nothing was written under $W).

## Verdict: PASS (no blocking item), with 7 should-fix items to settle before or with the go files

I found no program and no Viper text, within the designs as decided in $S/m0-decisions.md, for which a wrong
"verified" follows. The soundness argument of item 17 is not valid as written, though: it holds only with three
premises the record does not state (should-fix 1). All three hold in the base code and in the lint design.

## What I ran

Run 1, $SP/attack1.vpr (S61's prelude and 13 rows, plus `ps_mix`: a read-only global of `char *` cells at `write / 2`,
one literal at `write / 2`, then the 13 rows; `alloc1`: a fresh one-cell block). Output $SP/attack1.out, 13 errors:
- a01 `assert false` after `program_start`: fails. a02 the same after `ps_mix`: fails. The rows are not contradictory,
  also with a read-only global, a literal and argv each at `write / 2`.
- a03 `ARGV_LIVE(block_of(argv))`, a04 `ARGV_LIVE` of the block of `argv[argc]`, a05 of a fresh block: each fails.
- a06 the base's comparison row (`one_past_end`, lower.cpp:7446-7461) for `argv[0]` against a fresh heap pointer:
  fails. a15 the same for `argv[0]` against `argv[1]`: fails.
- a08 `perm(argv[0] cell) == write` after `ps_mix`: fails. a10 `perm(lvloc(block_of(argv)).lv) == write`: fails.
- a12 `offset_of(argv[0]) + 1 <= len(..)` (the place row of `argv[0] + 1`): fails.
- a16, a17 any permission on a cell or on the liveness cell of the block `argv[0]` points to: fails.
- Verified (no error): a09 (in the branch `argv == loc(GB_K(), 0)`: `write` on `argv[0]`'s cell and on the liveness
  cell), a11 (the use row of a loaded `argv[0]` under `argc > 0`, and of the same pointer rebuilt at its offset), a13
  (the use row of `argv[0]` with no guard: null when `argc == 0`), a14 (two calls of `program_start`: `write` on the cell).
- a07 carried an extra assert of mine that failed for an unrelated reason; b01 is its clean form.

Run 2, $SP/attack2.vpr, output $SP/attack2.out, 7 errors:
- b01 VERIFIES: `t := argv[0]; q := alloc1(); if (t == q) { exhale acc(lvloc(block_of(q)).lv, write); assert (q != null)
  ==> ((perm(lvloc(block_of(q)).lv) > none) || ARGV_LIVE(block_of(q))) }`. A freed block's pointer passes the use row
  once the model has equated it with `argv[0]`. b02 (`assert false` in that branch) fails: the branch is feasible.
- b05, b06 the same use row after the free, without the equality: fails (as it must).
- b03 (`assert false` in a09's branch) fails; b04 (`assert false` after two calls) fails: a09 and a14 are not vacuous.
- b07 a callee that takes the whole `write / 2` of the cells and returns it, then a reload of `argv[0]`: the use row
  fails (the values are havocked: fail closed).
- b08 the comparison row for `argv[0]` against one past the end of a fresh block: fails.

Run 3: $S/il-analyst-m/p2/v2.vpr (the spike without the `ARGV_LIVE` loop invariant, `amt_0` local): "Silicon finished
verification successfully in 2.76s" ($SP/v2-repro.out).

Base encoder, Viper only (`$S/frozen/base/cerastes verify .. --cerastes_verify_selftest=silicon_timeout`), files in $SP:
- pa.c a `CERASTES_PURE` function that compares two pointers, called from code: `#cerastes-spec_call_in_code`.
- pb.c `int (*f)(void) = main;`: `#cerastes-unsupported_type` (no pointer to a function: `main` is reachable only by name).
- pc.c a bodiless `bool same(char *a, char *b) CERASTES_ENSURES(r, r == (a == b));`: accepted; the trusted method's
  `ensures` is the model's identity `p_a__0 == p_b__1` with no comparison row ($SP/pc.vpr).
- pd.c `__attribute__((constructor))`: `#cerastes-unsupported_attribute`.
- pe.cpp `namespace ns { extern "C" int main(int argc, char **argv) {..} }`: EDG warning #2949-D, accepted as an ordinary function.
- pf.c `char *argv[argc + 1]`: `unsupported_declaration` (a variable length array parameter).
- pg.c `int main(register int argc, register char **argv)`: accepted.  ph.cpp a friend-defined `main`: EDG #404.

## Blocking

None.

## Should fix

1. **Item 17's soundness argument is false at one step as written** ($W/internal/decisions/0075-chars-and-strings.md:737-743,
   "so it is never proved of a heap, local or freed block a real execution could load"; repeated with a wrong mechanism in
   $S/design-m-vir.md:191-195, "their own use row, at the `==`, is evaluated first and fails"). Run b01 shows the step
   needs more than "uninterpreted, one source": any path on which the model holds `argv[i] == q` proves
   `ARGV_LIVE(block_of(q))`, and the comparison can be made while `q`'s block is live and the block ended afterwards.
   A real execution can take such a branch: C23 6.5.9 (6) lets `argv[0]` equal a pointer one past the end of another
   object, and the model then calls the two blocks one. What closes it is outside item 17's text:
   (a) every `==`/`!=` of pointers in code carries the `pointer-comparison` row (0028 item 3, 0037 item 12; one site,
       $S/base-wt/src/vir/lower.cpp:17404-17412, row at 7446-7466), and for `argv[i]` against any non-null pointer not
       provably in its block the row is unprovable, because `program_start` row 9 gives `offset <= len` only (a06, a15,
       b08). So no verified path holds such an equality. Row 9 must stay `<=` or the argument must be redone.
   (b) an equality stated by a contract is the model's identity with no row (0037 item 12), so it must never reach code
       as an assumption: true for verified callees (their body's comparison carries the row and needs atoms the entry
       cannot lend on `argv[i]`), for `pure` functions (pa.c), not for a trusted contract (note 1).
   (c) `program_start` is called exactly once, with the entry's own formals (a14).
   Fix: amend the record's paragraph and design-m-vir section 3 to state (a) to (c); no code change. Audit M should
   then check (a) on the emitted Viper of a test, not on the argument.
2. **No must-fail test puts the weakened use row against a block that ended** (invariant 2 for the disjunct). None of
   the 25 pre-registered `tests/memory/negative/main_args_*` files (nor of the 11 positive ones) uses `malloc`, `free`, a block-scope array or a
   pointer comparison other than with a null constant; the self-test list ($S/design-m-vir.md:263-272) has
   `ma_free_fail` only. Under D1 wide the disjunct is on every pointer use of the entry, and every existing `lifetime`
   test is in a function or program that prints no disjunct. Add, each in `main(int argc, char **argv)` so that the
   row carries the disjunct: a use of a freed heap pointer (`lifetime`); a use of a pointer to a block-scope array
   after its scope (`lifetime`); `argv[0] == p` for a live heap or local `p`, `argv[0] == p + 1` and
   `argv[0] == argv[1]` (`pointer-comparison`: these pin premise (a)); `free(argv[0])` and `free(argv)`;
   `argv[0][0] = 'x'` (a write of a string: among the C tests only the read is pre-registered; the self-test has `ma_charwrite_fail`); `argv[0] + 1` (`out-of-bounds`).
3. **Refusals with no pinned test** (invariants 2 and 3). Pre-registered: `argc_only`, `const_argv`, `envp`, `long_argc`,
   `unsigned_argc`, `requires`, `call_main`. Missing: D2 (an `ensures` that names `argv`, $S/m0-decisions.md:11-12); an
   `ensures` atom on this entry; and the six deviations of $S/m0-decisions.md:28-33: an array bound, a default argument
   (C++), a marker on a parameter (`CERASTES_OWNING char **argv` is accepted today as an ordinary function,
   $S/design-m-encoder.md:66: with the entry it would be a write share of the array), a C `static main` with
   parameters, a non-`int` result, a bodiless `main` with another list.
4. **Where the encoder calls `Builder::give_entry_args` is underspecified** ($S/m0-decisions.md:13-18 says only "before
   `set_entry`"; $S/design-m-vir.md:44-49 against $S/design-m-encoder.md:109-117). Two encoder rules read `requires_`
   with opposite needs: the partner rule for an `ensures` atom must not see the synthetic clause (else
   `ensures reads_range(argv, argc + 1)` on `main` finds a partner and only check.cpp stops it, as an internal error
   and not at the C line: invariant 7), and whatever frames an annotation read of `argv[i]` in `main`
   (`main_args_nullptr.cpp:19` has `CERASTES_CHECK(.. argv[argc] == nullptr)`) may need to see it. State the order,
   and make each rule name the synthetic clause. Not a soundness hole: check.cpp refuses every `ensures` atom of the entry.
5. **The backstop's "field by field" has fields with no rejection case** ($S/design-m-vir.md:237-239 against the list at
   274-276): `c != nullptr` (the offset form of a range atom), `string_atom`, `implicit_atom`, a base that is
   `Formal(0)`, a count `1 + argc` or `argc + 2`, an entry that is `lemma`, `pure`, `predicate` or trusted, an entry
   with two parameters and no body, an `ensures` that names `Formal(1)` under `old`. One `marej_*` case each.
6. **Two pre-registered expectations contradict decision 8** (`lifetime`, $S/m0-decisions.md:34-35):
   `tests/memory/negative/main_args_pass_load.c` (`error permission @ L14`, the helper's load at line 14) and
   `main_args_global_reload_other.c` (`error permission @ L15`). Settle them before the code's first run, with the
   reason in the header, not after a failing run (invariant 1).
7. **The lint design names P2 and S as the soundness pin and calls the rest hygiene** ($S/design-m-lint.md:38-41, 172-174,
   327-335). E1 and E2 are also soundness pins: a second call of `program_start` gives `write` on every cell of `argv`
   and on its liveness cell (a14, b04), and other actuals would state the 13 rows of another array. Say so in the
   design; keep `arg-call-doubled`, `arg-call-moved` and `arg-call-actuals` counted classes with ablation twins. Two
   twins to add: an accepted rule-B line with a second statement after it (the base refuses two statements on a line,
   base copy `scripts/lint_viper.py:20767-20800`: show it holds for this line), and, since ALIGN 8 now admits a
   compound `X`, a rule-B line whose `X` is crafted to unbalance the text (`X` read as the whole balanced operand,
   compared with the builder's text).

## Notes

1. A trusted contract that returns a pointer identity (pc.c) hands the entry the equality of b01. It is unsound
   before Part M already (the model decides `&a + 1 == &b` false); Part M adds a consequence, not a cause. List it
   with the trusted contracts' obligations; no change in Part M.
2. a09: in the branch `argv == names` (`names` a read-only global of `char *` cells at `write / 2`; the comparison row is
   provable there, both operands being strictly inside their blocks by row 5), the model holds `write` on `argv[0]`'s
   cell and on the liveness cell, so a store `argv[0] = 0` would verify in that branch. No real execution takes the
   branch (the argument array is not an object of the program), so no wrong verdict; but "no program can write
   `argv[i]`" (item 17, $S/design-m-lint.md:113-115) is "no reachable code can". $S/design-m-vir.md:209-211 has the
   arithmetic on the wrong location: a literal's cells are `v_schar` and argv's are `v_ptr_schar`, so the only
   location they share is `lv`. Not determined: whether a `const` array of `char *` is a read-only block in the
   encoder (record 0075 item 11), i.e. whether the C program exists.
3. Forms. `register` on the parameters (pg.c) passes E5/E6 as written and becomes the entry: harmless, pin it or
   refuse it. `namespace ns { extern "C" int main(..) }` (pe.cpp) is the linker's `main` and is lowered as an ordinary
   function: sound (nothing is assumed), ill-formed C++ that EDG only warns about. A C `static int main(void)` stays
   the entry (unchanged; no call or pointer reaches it). The rows say `ptr_schar`: a configuration with unsigned
   plain `char` fails closed at the backstop.
4. The two designs name an unnamed parameter differently (`arg1`/`arg2` in $S/design-m-vir.md:62, `p_arg__0` in
   $S/design-m-encoder.md:47); the lint's P1 pattern accepts either.
5. For the other agents: `setsid timeout 300 <cmd>` typed in an agent's shell forks and returns at once (my first run
   came back with rc 0 and an empty file while Silicon ran on); `setsid -w` waits.

## The six questions

1. Not provable for `argv`'s own block, the null slot, a fresh block, a freed block (a03, a04, a05, b05, b06); an
   offset pointer stays in the block and its place row fails (a12); a stored and reloaded pointer keeps the value or
   loses it (b07); outside the entry no method prints the disjunct or holds the fact. A block equal "only in a branch":
   closed by the comparison row, not by item 17's text (should-fix 1).
2. Nothing concludes more than liveness: the row is an `assert`; a read, a store, a `free` and every atom ask for a
   permission nothing grants (a16, a17, a08, a10); a callee is given `WF` only (pc.vpr). Code read: lower.cpp:7403-7441.
3. The 13 rows say nothing beyond 5.1.2.3.2 (2) except separation from blocks the program holds, which is true. Not
   contradictory (a01, a02). The read share is the conservative choice. No write of `argv[i]`, no `free`, no write of
   a string on a reachable path (note 2 for the unreachable one).
4. The lowering emits no `inhale` or `assume` at all (`grep` of the base), a function yields its method and `__wf`
   only, and the design prints the clause in neither: I see no path by which it is assumed. A user's contract: see
   should-fix 4. This is a design read; the code does not exist.
5. Each escape listed in the question is refused by D, P2, S or E1/E2 as designed; see should-fix 7 for what the
   design should say and two twins. I ran no lint (no code; the live file was not read).
6. No accepted form is other than the program's entry; see note 3.

## Reproduced, and not

Reproduced by my own runs: spike v2; the fixture equals `p2/v0.vpr` (`cmp`); every claim above marked with a run or probe name.
Read, not re-run: `p2/v0, v1, v3, v4, v6` outputs (they say what $S/design-m-vir.md:112-119 says); the four S61 twins
(headers only); `p1`, `p3`; edg-backend-m's `forms.out`.
Not determined: anything about code not yet written (lowering, backstop, encoder tests E1 to E9, the lint); the EDG
fields E7 and E9 read (`declared_type`, `has_default_arg`), which `--il_display` on `argv[5]` and a default argument
would settle; `struct_ptr_uses` (S2), read in the design only; note 2's C program.
