# Audit A (S11 session 1): Part A, the cell place of a pointer local of an array-allocated type

Auditor (fresh instance), 2026-12-21 23:46Z to 2026-12-22 00:32Z. Snapshot `aa555bda` read in `S/audit-a-wt`; binaries
`S/frozen/a1` (new) and `S/frozen/base`. S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`.
Probes `S/audit-a/p/` (95 files), outputs and Viper `S/audit-a/out/`, logs `S/audit-a/batch1.log` to `batch16.log`,
the table of all 145 verifier runs `S/audit-a/runs.txt`. One verifier run at a time, each under `timeout` and
`setsid --wait`; nothing of mine is running (the `frozen/base/cerastes verify tests/long/...` in `ps` is not mine). [R] = read in code or in output I produced; [I] = inferred.

## Verdict: passed (no blocking finding; no should-fix in the code; one should-fix in the evidence; notes)

- **No wrong program verified.** 61 runs of 39 wrong programs (39 in C23, 22 of them again in C++20) all end with exit 1 [R].
- **No correct program that verifies on the base fails on a1.** 12 correct programs verify on both; 4 that fail on the
  base (the lifted limit) verify on a1; each correct program that fails on a1 and was run on the base fails there
  with the same first error (`e03c`, `f01`, `k04`, `k05h`) [R]; `k05`, run on a1 only, is `k05h` with the array function.
- **No exit 3** in any of my runs (exits seen: 0, 1, and 2 for forms the front end refuses) [R].
- Blocking list: **empty**.

## Why a wrong program cannot verify through this diff (the argument, then the runs)

1. Every line Part A adds is a declaration, a `perm` snapshot or pure ghost assignment, an empty `if`, an invariant, a
   back-edge `assert`, or an arm/disjunct of a read chain. `src/vir/lower.cpp` emits no `inhale`/`assume` at all (`grep`:
   4 hits, all comments) [R]; the Viper of `heap_array_loop_cell_either.c` has none, and only the four tagged domain
   axioms [R]. An invariant is proved at entry and at the back edge by Silicon, so a wrong guard (a stale or wrong `tk_`,
   a missing apart conjunct) can only lose a cell or fail the entry check: two places on one slot ask for more than the
   function holds [I, the record's argument; every probe of item 1 below agrees].
2. The read chains: the value arm and the framing disjunct of a place are one expression (`inv_place_disjunct`,
   `lower.cpp:7110-7118`, used at 7080 and 7220), the flag arm is the same condition on `kd` (7087-7092), and every arm
   reads the same term, so framing cannot pass while the chain yields `inv_dummy` (the constant 0, 6506) [R]. `Place::wg`
   is read only there (7087, 7114, 7116) [R].
3. `flag_follows` (32395): the removed early return was reachable for integer pointees only (`array_allocated` is
   `pointee.is_int()`, 2906-2910), and both callers emit the clause as `auto_invariant` (32375) and `emit_assert` (32657):
   proved, never assumed [R].

## The attacks (briefing items 1 to 9). "check@L" = the false check is the reported error.

| # | Shape | Program(s) | a1 result |
|---|---|---|---|
| 1 | cell + another root's range place (r in p's or q's block) | `a01` | check, C23 and C++20 |
| 1 | cell + its own range place (block parameter of one int) | `c02` | check |
| 1 | cell + a range parameter (named / not named; conditional) | `a02`, `a03`, `c03`, `c04` | check (a02, c03 both modes) |
| 1 | cell + a local array | `a04` | check, both modes |
| 1 | cell + an array part (heap structure; parameter's) | `a05`, `a06` | check, both modes |
| 1 | cell + an owner: local `int`, local structure, member, static global | `a07`, `e02`, `e01`, `e03` | check (a07, e01, e02 both modes); `e03`: `permission` at the invariant (see N5), the check not reached |
| 1 | cell + a parameter's cell (invariant about `*q`) | `a08` | `invariant-preserved`, both modes |
| 1 | cell + a holder named in the loop | `a09` | check, both modes |
| 1 | cell + a written `owns_block` site on the same block | `a10` | `permission` at the invariant, both modes (see N4), the check not reached |
| 1 | two pointer locals, the earlier null or equal; `long` beside `long long`; `char` | `c08`, `j01`, `c09` | check (c08, j01 both modes) |
| 2 | stepped (`hb_`) over a held array; assigned to another member; to another block | `b01`, `b02`, `b03` | check (b01, b02 both modes); b03 `null-dereference`+`permission`+check |
| 3 | `free` in the loop; a callee that keeps the block; a callee's block assigned into `r` | `b04`, `b05`, `b06` | b04, b05: back-edge `permission` + `leak`; b06: `null-dereference` and `permission` at the write, back-edge `leak` |
| 3 | owner freed and replaced in the loop, the old cell read after | `e04` | `permission` + `uninitialized` |
| 4 | invariant read through `r` whose places are all off (alias of the earlier root) | `b07` | `invariant-preserved`, both modes |
| 4 | `cerastes_old(*q)` in `ensures`, the loop writes through `r` | `b08` | `postcondition` |
| 4 | a written `owns` atom about a read share (parameter's; callee's) | `n01`, `n02` | `permission` at loop entry (n01 both modes) |
| 5 | write through a later alias; through a callee; whole-block fill (range parameter; held heap block) | `b09`, `b10`, `b11`, `g03` | check (b09, b10 both modes); g03: `uninitialized` at the call, then the check |
| 5 | the flag: a member never written, read after; hand-off of an unwritten cell to an owner | `b12`, `e05` | `uninitialized` |
| 5 | structure freed in the loop, member read through `r` after | `c06` | back-edge `permission`, `postcondition`, `leak` |
| 9 | false check at the end of the BODY (cell, range and member places on one loop) | `b13` | check, both modes |
| 9 | false check after a loop with four kinds of place | `b14` | check, both modes (69 s, 81 s) |

Refused by the front end (exit 2), so no evidence either way [R]: a counted allocation of structures (`c01`),
`cerastes_old` in a loop invariant (`c05`), contracts mixing `owns` and `owns_block` of one pointer (`g01`, `g02`), a C++
reference (`d01`). `c07`, `m03`, `r03` were faulty probes of mine (same result on the base where run).

## Second question: correct programs, base against a1 [R]

- Verify on both: `r10`, `r11`, `r13`, `r14`, `e06c`, `f02`, `h06`, `h07`, `k01`, `k02`, `m01`, `m02`.
- Fail on the base (the pinned limit), verify on a1: `r12`, `h11` (nested loops, a `break`), `h12` (`for`, `do`), `k03`.
- Verify on a1 (base not run): `r01`, `r02`, `r04` to `r09`, `t01` to `t03`, `j02`, `k07`, and the heap units without
  the array `t01n`, `t02n`, `e06n`, `f02n`, `k07h`.
- Fail on a1 and identically on the base (not regressions): N4, N5, N6, N7 below.

## Findings

**S1. Should fix (evidence, not code): the 38th program was not classified by the tool.** `classify_va.py --dirs` takes
only files present in both trees (`tools/classify_va.py:767-770`), so the F1 file (in the base under `negative/`, in a1
under `tests/memory/`) is skipped without a word; `a1/classify-vpr.txt` holds 74 files = 37 programs, not 38 [R]. I ran
the pair by hand: both modes are accounted for (`k1=25 k2=0 k3=2 k4=0 k5=0`); the tool then prints FAIL for map rows only,
which are the moved path and the header's one-line shift [R]. So "every line accounted for" holds for all 38, with this
hand step. Fix: have the tool list base-only files (or record the hand pair in the proof).

**N1. Note: the classifier does not check that a guard is complete.** Three text mutants of
`heap_array_loop_struct_member_ptr.c.c++20.vpr` are all reported `ok`: the receiver conjunct `(v_r != v_p)` dropped from
`r`'s cell place (8 lines), conjunct 4 dropped (8 lines), conjunct 4's antecedent replaced by `(v_p == null)` [R:
`is_extra`, `tools/classify_va.py:259-273`, accepts any antecedent and needs no conjunct beyond `B != null && !tk`].
Controls are refused (`acc` at `write`, an added `inhale`) [R]. Each mutant is fail closed (item 1 of the argument), so
this is not a soundness hole; but V-A's "0 failing" says "no line of another kind", not "every guard holds conjuncts 3
and 4". That rests on the `s11a_*` text checks and the six `lower.cpp` mutants, which I did not re-run.

**N2. Note: reproduced as claimed.** 74 changed files = 37 programs, all on `va-list.txt`, 12,620 common files identical,
no map changed where the Viper did not; classifier 0 failing, `k1=2500 k2=64 k3=72 k4=428 k5=0`; self-test: the 30 changed
cases are `va-selftest.txt` exactly, 0 failing, `k1=1125 k3=27 k4=53 k5=0`, the 24 new cases are all `s11a_*`;
`rejections.txt` byte-identical to the base (`cmp`) [R]. `h1c_free_in_the_loop` 3U to 4U is what the build report says:
the mapped rows at `t.c:63` are base 131, 132, 135 and new 150, 151, 154, 157; line 154 is the cell place's back-edge row;
the expected failing line is still the range row (L150) [R]. Six of the new tests run directly give their `expect:`
(`either` and its `_old` twin, `invariant_about_zero`, `written_site`, `owner_handoff_read` and its `_uninit` twin) [R].

**N3. Note: the self-test vacuity twins put `check(false)` after the loop, not in the body** (`selftest_cases75.inc:378-464`,
"the same with check(false) after the loop") [R]. A contradiction among the invariant's conjuncts shows after the loop too
[I], and my body probe `b13` fails as it should in both modes [R], so nothing is hidden today.

**N4. Note: kind 5 has no C test that fails on its row alone, and probably cannot have one.** For `f01` (a written
`owns_block(u)` and `r = &s->b` of the same block; correct) the base already reports "the invariant of this loop owns
`u`, which may be `*r`" from two rows (Viper lines 132, 135); a1 has four (153 to 162), and the first of the older ones
fails first [R]. The new rows look implied by the older ones [I]. The program is a false alarm on the base, on a1 and in
a unit without the array alike (`f01n`) [R].

**N5. Note (base too): an owning static global named in the invariant beside an alias `r = gv`** is reported
"the invariant of this loop owns `gv`, which may be `*r`" (`e03c`; same on the base and without the array, `e03n`); it
verifies when the invariant does not name the owner (`e06c`) [R].

**N6. Note (base too): 19a does not lift the limit beside a structure parameter that may be null.** `k04`
(`o == NULL || owns(*o)`, `o` named in the loop, `b = get()` written in it): `permission` at the write on a1 as on the
base [R]. On a1 this is consistent with the receiver residual of question 763 (`b != loc(member(o, k), 0)` with `o`
null) [I: I did not read the failing Viper row]; with `o` never null the loop verifies (`k07`) [R].

**N7. Note (base too, not a loop matter; not determined whether it is known):** a callee that takes a cell
(`put(b)`, `requires(owns(*p))`) after `b = get()`, in a function that also holds `owns(*o)` of a structure parameter:
"returns without owning `*o`, which its contract promises". It fails without any loop (`k06h`), on the base in a heap unit
without the array (`k05h`), and verifies once `put(b)` is removed (`k07`, `k07h`) [R]. A grep of the pins for this
message with a `put`-shaped callee would settle whether it is listed.

**N8. Note: T-A against the tree.** Every reader of `Place::value` and `Place::suffix` in the loop code that my grep
finds is in a T-A row [R for the grep; I for the line shifts]. One row reads as "nothing new" and is not: the body and
after-loop splits of an assigned pointer test `pl.suffix == sfx` (`lower.cpp:29590`), which the new place now matches, so
such a pointer gains `if (v == B) { }` lines (kind 3, harmless, counted by the classifier) [R].

**N9. Note: time.** Same function with and without the unrelated array function, a1: three member pointers 21 s / 10 s,
four 38 s / 18 s; four member pointers and a held array 94 s; three pointers (one null) and a held array 92 s (`r06`);
`r10` 65 s on a1, 68 s on the base [R]. About twice the unit without the array, growing by about 1.8 per pointer local
[I, four points]. The time rule on the 38 is edg-backend's; I did not judge it.

**N10. Note: T-C.** No T-C code is in the diff [R]. The argument is about false alarms only; an undecided range test
costs a cell, never soundness [I]. My runs agree: `r05`, `r09` verify, `c03`, `c04` are refused at the check [R].

## Not checked

- The lint's diff and its tests (Audit LA's). The time rule, Part U's sweep, the full check, the box.
- The 38 programs and the changed self-test cases through Silicon (others' runs); the six `lower.cpp` mutants; 68 of the
  74 new-test runs.
- vlibc's own sources verified with this binary; the long tier (merge sort) through Silicon.
- C++20 for 17 of the 39 wrong programs and for the correct ones; `--strict-init`, `--strict-owner`.
- Heap arrays of structures, references, `cerastes_old` in an invariant (all refused); an array part of a global
  structure and a pointer into a string literal (the two known base defects, left alone).
- Record 0060 item 11, 0054 item 3 and 0064 item 15 were read only through the code that cites them; the H1 reports only
  for their issue lists.
