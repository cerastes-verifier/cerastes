# Audit J: the joined tree (442d031b66, S/frozen/side-join1), Opus, 02:03 to 03:23 on 2026-12-31

**Verdict: no BLOCKING finding.** No wrong program verifies through a meeting of two rows, in 343 programs of my own on the joined build in C23 (214 reached Silicon, 129 were refused by the front end); 31 of them also ran in C++20.
Two SHOULD-FIX, both in the Viper lint: the full check's lint stage is red on the tree as committed (HEAD 017f379d08). One is being repaired; the other nobody has listed.

Programs `audit-J/p/`, outputs `audit-J/out/<name>.<join|base>.<c|cxx>`, runs up to 03:06 also in `audit-J/table.tsv`. Most names ending in w are wrong programs.

## SHOULD-FIX

**1. The lint is red on two new tests: S15's const-leaf rule cannot type an atom rooted at a loaded pointer.** Not in edg-backend-J2's lint run: the tests were committed after 442d031b66.
- Files: tests/memory/const_mem_loop_owns_range_guard_loaded.c (1 finding a mode) and negative/const_mem_loop_owns_range_guard_loaded_unheld.c (4 a mode): 10 lines, e.g. `:190: a loop's written atom takes what
  the function holds of v_pp__0.v_ptr_struct_0_one, a leaf that no // cerastes:const-leaves word names`.
- Cause: `aw_note_leaf_root` (src/vir/lower.cpp:18573 at 442d031b66) notes a root only where it is a pointer LOCAL; the atom `cerastes_owns(**pp)` is rooted at a load through a parameter, so no word goes on the head.
- Older than the join: S15's own build and lint give the same finding on the same file (`audit-J/vpr/loaded.s15.vpr`). The encoding is right (the row and amounts are those of a const leaf); the net does not know the leaf.
- Evidence: `audit-J/vpr2/` holds the Viper of the C tests added since 442d031b66 (28 files, joined binary); only these four are reported. The uncommitted repair in W/scripts/lint_viper.py does not cover them (run at 03:11).

**2. The lint is red on 20 files of S21 under M4.8's rule (a true meeting of two rows; fails closed).** S/proof/item4/lint.log: `a line with a ! beside pointers' blocks and offsets that this rule cannot read (record 0088 item 1c)`,
10 tests `loop_atom_read_*` in both modes. S21's lint alone is clean on the same file, M4.8's alone reports it.
- Cause, tried: `_OrderParser` does not read `forperm t: Ref [t.tok] ::`; the body alone parses. S21's item 7 puts a range's membership test under the `!` of a written atom's guard in the leak row.
- An uncommitted repair stands in W/scripts/lint_viper.py; with it these files are clean. I read its diff, did not audit it.

## NOTES (all fail closed)

3. **Right programs that end in exit 3, on the base too:** a written `owns(*c)` or `owns(c->y)` where `c` points at an element of a named local array of structures (`nn8m`, `nn1n`: base 3, join 3). The array place and the atom both claim
   the cell. S15's Part W opens the same end for a structure with a `const` member (`nn1c`: base 1, a refused right program; join 3). I did not find it in the records I read; for m8.md if it is not listed.
4. **A `const` member is forgotten where its mutable neighbour is kept** (`z15` against `z14`): `poke(&a)` in a loop, then `check(b.x == 5)` fails and `check(b.y == 6)` verifies. `Place::unsaid` goes by field (lower.cpp:35920) and does not ask
   S20's targets; a `const` ARRAY member of another object is kept (`z11`). `z15` fails on the base as well.
5. **Status 3 became 1 with a note, as 0088 item 2a says:** `nn1m` (base 3, join 1 and note). `s4w` and `nn1x` also end in 1 with a note; the base refuses the first and reports `permission` at the entry of the second. No run had status 0 with a note, and report.cpp (map_errors) cannot give one:
   a note needs a user error in the same function.
6. **Lint gaps that no test of the tree meets,** seen by linting 28 of my programs: an ordering in the guard of a written atom (`y < x || owns(*c)`: `q8`, `q12w`, `q16`, `q20`) is reported as a contract's meaning under a `!`, though the lowering is what
   1c says; an ordering beside a quantifier (`o8`, `q4`, `q7`) as "in a quantifier's body"; S21's subtracted snapshot over a `static const` array (`z1`; S21's lint alone too). A test of one of these forms will turn the lint red.
7. **Cost:** a loop with `w[0] == 0 || owns(*q)` over a range takes 35 s against 13 s on the base (`tt_z4`, side by side). The guard now reads the range (0087 item 7).
8. `W/build/tools/viper-tokens.jar` is stale against its source (the lint says so); bootstrap.sh rebuilds it.
9. A dead pointer in the guard beside a quantifier stays accepted (`e1`: `!(p < q) || cerastes_forall(..)`); without the quantifier it verifies on the base too (`e2`). This is the known class of S23 and question 2344.

## The brief's questions

1. **Named and capped amounts in loops: nothing.** Lends in the body, in the loop's condition and in a `do` condition, of one cell, a structure, a `const` leaf at the half, through `c ? &s.a : &t.a` and `&v[c ? 1 : 0]`; a kept share is reported in each
   (`a1`-`a5`, `w3`-`w6`, `m1`-`m10w`, `nn2w`, `nn3w`, `nn10x`, `g4w`, `g5w`).
2. **Kept values beside carried permission: nothing** (`kv2w`, `kv3w`, `s1w`, `s2w`, `t1w`-`t7w`, `u1w`-`u4`, `b1w`-`b5w`, `b2x`, `b2z`, `b3x`, `f3w`-`f6w`, `nn1x`, `nn4w`).
3. **S21's item 7 over S15's atoms: the false claims are reported.** Guards over a cell, a local array, a range, a member, a loaded pointer, a `static` structure's array, a cell that only another atom gives, each with a `const` scalar member
   (`c7`, `c8`, `c10`, `c11`, `q9w`, `q10w`, `q15w`-`q19w`, `nn9w`, `s11w`, `rs1w`-`rs6w`); also beside a quantifier under `&&` and in a `?:` arm (`q22w`-`q25w`). Over an array part a guard that reads memory is refused (`c5`), and so is a pointer
   that is loaded (`c4`); with a scalar guard the false claim is reported (`c9`). `written_array_roots`: `w1`, `w2`, `x2`, with right twins `r1`, `r2`.
4. **Orderings in S19's positions have one meaning for caller and callee.** `x < y` beside a quantifier under `||` and in an arm is "one block" on both sides: the call with two members is refused (`o1`, `o2`, `o4`), so is the `ensures` (`o5`) and the
   invariant (`o6`, `o7`, `d2w`); under `!` it is C's order on both sides (`o9`, `b9w`, `q3`, `q14w`). `classify_orderings` goes by node before any lowering, and an unclassified one is status 3; no program of mine reached that. An ordering in a
   quantifier's argument is refused (`q1`, `q2`). Beside a string result: a function that returns its other parameter under
   `r == NULL || (x <= r && ..)`, alone, with a quantifier on either side of `||` or in an arm, is refused at its `ensures` (`st1w`-`st5w`, `st10w`); the right one verifies with its caller's `p - sa` (`st8`); under `forall(..) || x <= r` the
   caller learns nothing of the result (`st6`, `st7w`: `lifetime` and `pointer-comparison` at its use). A string in a member array is refused as a string, so members cannot meet this trust.
5. **The driver's note: no test passes for another reason.** For the 85 must-fail C23 tests whose joined Viper is no single tree's text I compared the full messages of the owner's build (the base for older tests) with the joined build's: 85 of 85 equal
   (`audit-J/msg.log`).
6. **The listed files.** My own classification of the regenerated `.vpr` (hashes, paths normalized; `cmp.py`) gives 274 files that are no single tree's text, 139 in C23 and 135 in C++20. All 274 end as their `expect:` lines say (`mix-c23.log`,
   `mix-c++20.log`). That includes the 7 runs that edg-backend-J2's Silicon run lost to a signal (S/proof/item4/silicon.log), so those 7 are measured now. Of the four listed causes I read the first at its Viper
   (`loop_pointer_ordered_copy.c`: S19's guarded row with M4.8's test, right). I read the others in the report only, and did not re-run the inverse tools.
7. **Question 2243 (c): no way round found.** 13 spellings over a freed pointer (`g_plus` to `g_condlt`), 19 over an object that has ended (`h_*`: `const`, nested and row members, elements, casts), and 11 arguments that subtract, compare, load or pass a dead pointer, each under
   `||` and in an arm of an invariant and in a `check` (`k1`-`k11`, `c`, `t`): all refused, except `&*p`, which is the plain `p` that 2239 accepts (`g_addrderef`). (The other `g_*` files stop at their `calloc` and show nothing.) `cerastes_strlen` in an argument is refused in the three positions (`sl3`, `sl4`), and
   left of `||` in an `ensures` so are `p + 1`, `&p[1]` and `p == NULL ? 1 : 2` of a freed `p` (`dl1`-`dl3`); the plain `p` is accepted there too (`dl4`, as 2239 says). A `const` member array is refused in every position by 0082 item 6, so S15 opens nothing.

Also looked at: no `inhale`, `assume` or axiom is added in `src/` outside the self-test cases (grep of the added lines: only comments and `rank`, which has no axiom). A trusted contract that reads a `const` leaf through a quantifier is refused in the new
positions too (`y1w`-`y7w`). Obligations inside a conditional argument are kept (`n1w`-`n6w`). A false `ensures` of a `pure` function in the new positions is reported (`pf1w`, `pf2w`).

## On the base
No wrong program of mine verified on the joined build, so none needed the base's answer. `b3w` and `s7w` verify and are right: `v->data` is null throughout, by the kept value; their real twins `b3x` and `t1w` are reported.

## Not measured, not reached
- Stopped by a limit on the joined build: `s5w`, `nn1w`, `nn10w` (smaller forms `s5x`, `nn1x`, `nn10x` are reported) `st9w` (`!(r < x)` in an `ensures` used as one array; no smaller form run) and `z9` (on the base too; no smaller form run).
- Some wrong programs fail for a second reason as well or were refused before the point (`c1`, `c2`, `c6`, `f1w`, `f8w`, `w7`, `w9`, `rr*`): they show nothing.
- Not tried: predicate instances and list walks in loops beside the other rows; calls through function pointers in such loops; ghost statements and lemmas; `--strict-init`, `--strict-owner`; the long tier; string results with a cap.
- The C++ library row: only the driver's joined text was read. No program combines it with another row; C++ references are refused, so C++ runs are the C subset.
- The commits after 442d031b66 (Commit T's messages among them) are not audited; of them I used only the new tests.
