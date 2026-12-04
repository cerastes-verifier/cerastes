# Audit round C-d, snapshot refs/tmp/e2-j43 (4aa7a2f4): re-read of round three's fixes

**Result: X1 is not closed. No wrong program verified, but two program families that this session newly accepts still end in exit 3 where the pre-session build rejected them with exit 2.** V1 holds, and items 3, 4 and 5 hold.

Everything ran with `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/cerastes` (sha256 `f18734b2…`, same at start and end). `diff -rq` of that worktree's `src` against the audit worktree's `src` is empty, and nothing in `src` is newer than the binary. All probe files are under `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2/audit-C-d/` (called `A/` below): `A/ledger.txt` maps findings to files, `A/results.txt` has one line per run (954 runs). Nothing was edited, built, committed or checked out; `ps` shows no process of mine.

## 0. First: exit 3 (no wrong verdict found)

### F1. Blocking: the backstop X1 was to close is reached again, in a contract and in a loop invariant

A pointer argument at an offset used as a **value inside the index of an unindexed read of another, bare pointer** passes `apply()` and stops in `fq_resolve`.

```c
// A/x/x15a_inv.c (exit 3, c23 and c++20); A/x/x15a_contract.c is the same in a requires
CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mi(a + 1, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0] + b[0]; }
```

- **Messages:** "a read the bound variable does not index, under a quantifier whose pointer argument is at an offset, reached lowering (record 0065 item 10)". The contract form adds a second, different backstop: "an argument of a quantifier outside its quantifier reached lowering".
- **Spellings that reach it:** `b[a == b]`, `b[(a == b) ? 1 : 0]`, `b[a != NULL]`, `b[a == b ? 0 : 1]`, `b[b == a]` (`A/x/x15a` to `x15d`, `x15h`), each in a contract and an invariant, both modes.
- **Dating:** the pre-session binary (`/home/mborland/Documents/cerastes/cerastes/build/cerastes`, 2026-12-03 09:11) rejects `x15a_contract.c` and `x15a_inv.c` with exit 2 (`A/base-out/`).
- **The form is accepted with bare arguments:** `x15a_bare.c` to `x15d_bare.c` verify; `x15i_inv_bare.c` verifies and its wrong twin fails at L9.
- **Cause, as read:** `clause_unindexed_read` (check.cpp:2927 to 2968) tests only the base of an unindexed read. `fq_resolve` (lower.cpp:11819 to 11863) resolves every `ForallArg` in the place, the index included, and stops on any whose argument is an `ElemAddr`.
- **A written quantifier is covered:** `forall(gidx, p + 1, q, n - 1)` is refused by `forall_shape`'s value rule (`x15e`). That is the rule report 17 deliberately did not apply at an application.
- **This answers the briefing's question on the value rule:** yes, there is a program where the lowering stops. I found none where it is wrong (section 2, item 1).
- **Fix that fails closed:** at an application, refuse an unindexed read whose address, base or index, names any pointer argument at an offset.

### F2. Blocking by round three's criterion: an application at an offset in a `check` or a `do … while (0)` invariant, when the callee's clause reads another, bare pointer unindexed

```c
// A/x/x07a_two_ok.c (exit 3, both modes)
CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
int f(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(m2(a + 1, b, 3) == 5); return a[0] + b[0]; }
```

- **Message:** "a read the bound variable does not index in a quantifier of a `check` reached lowering" (lower.cpp:12213), the message round three's `b5b` had.
- **Files:** `x07a`, `x07b`, `x07d`, `x07e`, `x07i`, `x07j`, `x07y` (check), `x07w` (do-once invariant), `x15f`; both modes.
- **Dating:** the base rejects `x07a`, `x07d`, `x07i`, `x07w` with exit 2. With both arguments bare (`x07n`, `x07x`) the base exits 3 too, so the mechanism is N1's.
- **Why I call it blocking:** `b5b` was counted under X1 with this message and this exit 2 to exit 3 history. The fix closed only the case where the unindexed read's own pointer is the one at the offset.
- **One rule closes N1 and F2:** the one report 17 names in its table row L2974, the same walk in the check form with no offset condition.
- **Outside the check form the same shape is right:** in a loop invariant and in a contract it verifies and its wrong twins fail (`x07o` to `x07v`).

## 1. Other findings

### S1. Should-fix: record 0065 as committed during this audit (5dbfb58f) says more than the code does
- "A clause that uses its pointers only as values is accepted at an offset" is contradicted by F1.
- "a `pure` application at an offset whose callee has a quantified clause that reads the pointer other than at the bound variable's index … is rejected" is broader than the code. `m2(p + 1, q, n - 1)` is accepted and right in a contract and an invariant, and exits 3 in a check (F2).
- The record's N1 sentence covers the bare argument only.

### S2. Should-fix (text): in C++ no spelling of an enumerator works as an atom's offset, and one message points at another's refusal
- `p + N` is refused by the encoder: "an enumeration value as an array index (write a cast to an integer type)" (`A/v/v_p14`).
- `p + (int)N`, `static_cast<int>(N)`, `+N`, `(int)EC::P`, `N - 1`, `(int)N - 1` are then refused by V1 (`A/v/w_09` to `w_11`, `v_p15`, `v_p16`, `v_p33`, `v_p34`).
- C23 accepts `N`, `N - 1`, `(int)N - 1`.
- Whether a cast enumerator was accepted on j42 is not determined: round three's table has only negative ones, and the lane's binary was rebuilt at 04:23, so I did not use it.
- V1's parenthetical (a shift, a 128-bit operand, an enumerator in an operator in C++) does not name the other spellings that draw this text:
  - a cast enumerator;
  - a C `const enum` object (`(int)ce + 0`, `w_19`, C23 too);
  - `'\xff'`, `L'\xffffffff'`;
  - `(int)4294967295u`, `(signed char)255`;
  - `65536 * 65536`, `1 << 31`.
- An element atom `owns(p[1 << 1])` is told about "the offset of a range permission atom".

### Notes
- **N-a.** `e2cc_offset_symbolic_ok` is an `lc` case with an empty body and no fail or vacuity twin. My C probe shows the form is not vacuous (`v_p36`: the `CHECK(0 == 1)` fails). `e2c4b_clause_unindexed_bare_ok` has no fail twin either.
- **N-b.** X1 also refuses `p + 0` and `&p[0]` (`x05c`, `x05d`). Fail closed.
- **N-c.** `minfirst(&*p, n - 1)` is the bare argument in C23 and verifies; C++ refuses `&*p` (`x05h`). Older mode difference.
- **N-d.** HEAD of the session worktree moved under me (5dbfb58f, documents only) and `scripts/test_lint_viper.py` changed (not mine). `src` stayed identical to j43 throughout.

## 2. Verdict per item

**1. X1 as fixed: the refusal holds where it fires; the claim that the backstop is closed does not hold (F1, F2).**
- **Reruns:** `b5a`, `b5b`, `b5d` give one error at the application's line (L5, L5, L6) in both modes. `b5e` verifies. `b5f` fails at L6 only.
- **Refused by X1 at the application, both modes:**
  - read spellings `*a`, `*(a)`, `a[0 + 0]`, `a[n - 1]`, and a mixed body (`x04a`, `b`, `d`, `g`, `i`);
  - argument spellings `&p[1]`, `1 + p`, `p + 0`, `&p[0]`, `(p + 1)`, `&(p)[1]`, `p + 'a'`, `p + sizeof(char)`, `p + 1u` (`x05a` to `x05l`);
  - a global and a `static` local array plus a constant in a check, a parameter and a pointer local in a check, a loop invariant, a do-once invariant, an `ensures` (`x05m` to `x05t`);
  - the clause under `||`, in a `?:` arm, in a second `requires` (`x03a` to `c`);
  - the clause's function taking the pointer in second position, swapped formals, the same formal twice (`x07c`, `x07h`, `x07k`);
  - pointer elements (`x11a`, `x11b`).
- **Refused at the callee's definition:** `a[i - i]`, `a[i * 0]`, a conditional index, `*(a + 0)`, a conditional base, a cast, `&a[0]` or `a + 1` in the clause, a clause with no indexed read (`x04c`, `e`, `f`, `h`, `x12*`, `x06b`, `d`, `f`, `x05w`, `x14*`). C++ also refuses `&*a` there; C23 treats it as the bare formal and X1 fires (`x06e`).
- **A callee of the callee:**
  - an application that reads memory in a `pure` function's own `requires` is refused at the definition (`x01b` to `d`, `f`, `g`, `h`);
  - in the body it verifies and its wrong twin fails (`x01a`, `x01e`).
- **The clause in the callee's `ensures`:** verifies at an offset and three wrong twins fail (`x02a` to `f`). I did not read whether the clause is used at the site.
- **Under a written quantifier:** refused (`x05u`, `x05v`).
- **Pointer as a value at an offset, no wrong verdict:** `x08a` to `x08h` cover `a == b`, `a != b`, `b != NULL`, one past the end, `a + 5`, two arrays, and `q == p` with offsets, in a check, an invariant and a contract. Every wrong twin fails at its line and every right one verifies.
- **Also right at an offset:** two classes (`x10a`), obligations (`x13a`, `x13b`), both arguments at an offset (`x07m`), ordinary calls with `a + 1` and `&a[1]` (`x09a` to `e`).

**2. V1 as fixed: holds.**
- **Reruns:** `e_r05`, `e_e01`, `e_r35`, `e_r36`, `e_r21`, `e_r17`, `e_r19`, `e_e05` are rejected in both modes (16 runs). In C23 the three enumerator files draw the older "negative constant" text.
- **Constants-only negatives:** 90 files, 172 runs, all exit 2 (`A/v/table.txt`); 19 more in `A/v/w_*`. None verified.
  - Rejected by V1's text or the negative-constant texts: casts, `?:` with a symbolic dead arm, `!0`, `true`, `sizeof`, `_Alignof`, character and wide constants, `constexpr` and `const` objects, enumerators alone and under casts, 128-bit, `LONG_MIN`, macros, all six atom forms, a structure pointee.
  - Rejected earlier by the encoder: the comma, compound literals, `_Generic`, a statement expression, `offsetof`, a floating constant, `(void *)0 == (void *)0`, `nullptr`, a builtin call, a `pure` or `constexpr` call, a pointer difference.
- **Symbolic, always negative** (`k - k - 1`, `(k & 0) - 1`, `k ? -1 : -2`, `-n`, …; 15 files, 30 runs): accepted, the function is vacuous, and every caller fails `permission`. The positive control (`A/v/c_pos_control_callers.c`, offset `k`) verifies the same caller shapes. No caller can satisfy one.
- **Positive spellings** (44 files):
  - accepted in both modes: `NM - 1` by macro, `sizeof(ga) / sizeof(ga[0]) - 1`, `'a' - 'a' + 1`, `1u`, `2 * 2 - 3`, `sizeof(int) - 3`, a `const` object, `2u - 1u`, `true`, `!0`, `(size_t)1`, `~0 + 2`, and C++ `constexpr`;
  - rejected: `1 << 1` and `2 >> 1` (both modes, V1), C++ enumerators (S2), `offsetof(…)` and `(int)1.5` (older encoder refusals).
- **One encoder path:** every atom offset is built by `make_range_atom` (encode.cpp:14330) and checked in `range_atom_operands`.

**3. N5's text and the B7 removal: holds.**
- The self-test diff removes exactly `e2c4b_noread_struct_check` (an `lcv` case) and swaps two needles; the new needle is a fragment of the new text.
- From C, both modes (`A/s/s01` to `s22`): every `pure` function with a structure-pointer parameter that is applied, carries a contract, or is the function of a quantifier is rejected (`pure_function` or `forall_function`). This covers `struct P **`, a typedef, a NULL argument and an offset argument. A call from code is `spec_call_in_code`.
- An unapplied one without a contract is not encoded at all: "verified (1 function)" counts only the other function, and alone it is "nothing to verify". So "accepted" there means ignored.

**4. The diff changes nothing else: holds.**
- **Read:** every hunk of check.cpp and lower.cpp. They add two refusals, reword two texts, and put the predicate in place of an identical condition; lower.cpp is a comment.
- **No program the base accepted can meet either rule.** An atom's offset operand does not exist on `main`, and `main`'s `apply()` refuses an `ElemAddr` argument for a named parameter.
- **Evidence** (`A/repro.done`):
  - self-test "4082 lowering cases written, 708 rejection cases checked, 0 problems"; the base's 7,476 files byte-identical, 688 new;
  - regeneration: 8,050 of 8,050 written, none missing;
  - the 7,832 `.vpr` in common with round three's regeneration are byte-identical; their maps differ only by the worktree path;
  - rejection record: 2,786 runs, 4,422 lines, no header mismatch; against round three's record 0 changed, 48 added (staged tests), 20 removed (deleted pins). The tool's exit 1 is that difference; every line of `A/rej.log` is classified.
- X1 refuses only what reached the backstop before. V1 does reject positive spellings this session had accepted (report 17's table, S2).

**5. The L33 pair: holds, both errors are right.**
- The file gives two `permission` errors at L33 and two at L42 in both modes, with no warning. `run_tests.py` itself was not run.
- **Content:** the first is the shape row (`offset_of(q) + n + 1 <= len(…)`), the second the permission row of the first member's cells. Both state the one defect.
- **Number:** fixed at two, not per member (`A/t/`):
  - one member gives the shape row plus `y`;
  - two or three members give the shape row plus `x`;
  - with `y` declared first, the shape row plus `y`.
- **Scalar pointee:** one error, because both rows carry the same text (`t4`).
- **Corrected caller:** verifies and concludes only what it should (`t1`, `t5`, `t7`).

## 3. Reproduced, not reproduced
- **Reproduced from report 17:** conditions (b) and (d), the `b5*` outcomes, the table's rows for shifts, 128-bit, enumerators and `k - 1`. The four new lowering cases under the pinned Silicon run directly (`A/sil/`): three verify, `_fail` finds one error.
- **Not reproduced:** report 17's mutations (e), its `run_tests.py` Silicon run, its "before" column (no j42 binary).

## 4. Not read, not run
- **Not run:** `check.sh`, `run_tests.py`, the lint, any mutant.
- **Not read:** the bodies of the new self-test cases beyond their names and comments; `apply_site_forall`; the encoder beyond the two `make_range_atom` callers.
- **My own artifacts, not findings:**
  - the L4 `overflow` in `x13a` and `x13b` (my clause has an unguarded `a[i] + 1`);
  - the parentheses error in `x14b`;
  - the first V1 batch in `A/out-v-first/` (a `(void)ga` the C++ encoder refuses; rerun without it).
- **Deviation:** I ran the main checkout's binary on eight probe files for dating; outputs are in `A/base-out/`.
- `A/` holds 385 MB. `A/regen` (276 MB) and `A/vir` (90 MB) are reproducible and can be deleted.
- Longest runs: 212 s (`x07v`), 186 s (`x07s`); everything else under 75 s.
