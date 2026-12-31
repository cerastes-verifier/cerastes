# Audit Q: question 2243 (c) with 2350, and 2241 (b)

Diff: 7fb4e95f99..429e4295e1. Builds: base (6a648313a2), tip (frozen/s19tip), q (frozen/s19q; its code.diff equals the diff's src/backend, src/vir, src/viper).
All paths below are under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/build/m4.8/s3/audit-Q/ (called A).

## Verdict
No blocking finding. The rule does what the owner's answer says, in the opened positions and only there. I found no spelling and no position that gets round it.

## Blocking
None.

## Should fix
1. **The audited commit alone leaves two tests red (4 runs).** tests/memory/forall_strlen_argument_or.c wants `verified` and tests/memory/negative/forall_strlen_argument_or_false.c wants
   `precondition @ L30`; q refuses both (exit 2, c23 and c++20: A/tests.txt). This is question 2351. The s19 worktree holds uncommitted versions that keep the expect lines and change the
   programs; I ran them on q and all 4 runs meet their expectations (A/tests-pending). Commit them with the rule, and log 2351 for the owner's review: the programs were written before the
   code, so changing them under an unchanged expect line is his to see. The base refused both programs for their position.
2. **The pending page and record text say too much about `s.a`** (uncommitted, outside the diff; fails closed). doc/modules/ROOT/pages/annotations.adoc: "In the same places the array argument is
   ... or a member array of a named object (`s.a`)", and record 0086 item 8: "a member array of a named object (`s.a`) is accepted". Both include the invariant of a `do ... while (0)`, where
   `s.arr` is refused by the older rule of record 0082 item 6 (A/m3/localst-once.c, refused on base, tip and q). Add "not in the invariant of a `do ... while (0)`"; the variable set before the
   loop verifies there (A/z/way_arr_once.c).

## Notes
3. **A dead pointer in the guard beside the quantifier still verifies in the opened positions.** Not a quantifier's argument, so outside 2243 (c) and 2239 as written; the tip has it too.
   - A/z/guard_ptr_new.c, loop invariant `p == NULL || cerastes_forall(nn, a, 2)` with a dead `p`: q verified, base refuses the position.
   - A/z/guard_arm_new.c, `p != NULL ? cerastes_forall(nn, a, 2) : true`: the same.
   - A/z/guard_len_new.c, a `check` of `cerastes_strlen(s) != 2 || cerastes_forall(nn, a, 2)` after `s` was consumed: tip and q verified, base refuses the position.
   The part that is wrong verifies on the base without a quantifier: A/z/guard_ptr_old.c and A/z/guard_len_old.c, both verified there. So it is the base's hole, S23's. I do not count it as
   blocking, because this diff did not open it; if you read the rule by the whole program, it is S19's and the owner's to decide. Record 0086 should name it beside 2239.
4. A plain dead `p` over no elements verifies in the opened positions (A/m/P-plain-{inv,chk,ens}.c on q), as question 2239 settled; `&*p` is read as `p` (A/m/P-ampd-*.c). Base: the older
   position verifies (A/m/P-plain-old.c).
5. The older positions keep the base's hole: `p + 1` and `lp->arr` over no elements in a plain invariant (A/m/P-p1-old.c, A/m/L-arrow-old.c) verified on base and q; `cerastes_strlen(s)` of a
   consumed `s` in a plain `check` (A/z/sl_hole_old.c) verified on base and q. Row S23, as the brief says.
6. In src/viper/selftest_cases120.inc the `In::Once` branch of `through` is never called: no self-test case pins that a member array in a `do ... while (0)` invariant is refused by the checker.
   The encoder refuses it by the older rule (A/m/L-arrow-once.c).

## What I reproduced
- **The hole at the tip, and its closing.** Verified on tip, refused on q, refused on base for the position: A/m/P-p1-inv.c, A/m/P-p1-ens.c, A/m/L-arrow-inv.c, A/z/sl_hole.c.
- **Positions** (A/gen2.py, A/show.py): 33 clause shapes x 8 places (while, for, do-while, check, two do-once forms, ensures, requires) x `p + 1`, `lp->arr`, `cerastes_strlen(s)`. Each program
  that the tip accepts and the base refuses is refused by q; each that the base accepts is accepted by q. Covers nested `||` and `?:`, `&&` inside, several clauses, `__extension__`, casts, `!!`.
- **Spellings** (A/gen.py, gen3.py, gencx.py, genz.py): 40 forms around `p + c`, 37 around `lp->arr`, 31 around a length, rows, typedef'd, `const` and array parameters, a macro, a second pointer
  argument, `pure` wrappers, a lemma's contract, results, C++ casts, `auto`, `std::launder`, `std::addressof`, lambdas, references. In opened positions q lets through only plain `p`, `&*p`, named
  arrays, `s.arr` of a named object, and integer arguments that read memory. Those last ones fail in Silicon when the object is dead (`permission` or `lifetime`: 10 programs, A/run1.txt).
- **Nothing lost:** over 1,606 programs run on the three builds, none is accepted by the base and refused by q (encoder verdicts, Silicon cut at 0 s).
- **Older positions unchanged:** my own regeneration over the author's file list, 3,116 runs, tip against q: 1,119 Viper files with their maps and 1,558 outputs, 0 differ. The two strlen tests
  were in their pending form there, so they do not show as newly refused.
- **Checker's mirror:** read side by side with the encoder. Same two helpers, same tests, on the union of marked quantifiers and do-once invariants. Self-test on q: 6299 lowering, 2067
  rejections, 0 problems.
- **Ways out, on q:** a pointer set before the clause (`a + 1`, `sp->arr`, a row `m[1]`, also for do-once), a length set before it (do-once), `g || cerastes_forall(f, p + 1, 2)` in a contract:
  all verified (A/run2.txt). With a dead `p`, `q = p + 1` reports `lifetime` (A/z/way_dead.c).
- **The 11 new tests:** 22 runs on q, all as their expect lines say (A/tests.txt).
- **Item 2:** the 12 places of the value in code, tests and record 0011 item 11 all say 256m, and the joined branch m4.8 has the same 12 and no other. In each command only that word changed.
  c3_static8.c, c23: at 128m exit 3, no verdict, 61 s and 38 s, 3.87 and 3.96 GB; at 256m verified, 67 s, 3.85 GB. string_src.c: 85 s and 3.47 GB at both. The author's times are lower (39 s, 76 s); the machine
  was loaded in mine. The memory figures agree within 0.12 GB.
- No inhale, assume or axiom is added by the diff.

## Not reached
- The rest of test_run_tests.py, check.sh, the token tool at 256m, the C++ run of c3_static8, and the other two heavy programs of the author's table.
- `native-ok` of the new tests was not run; three of them compile cleanly with gcc 16 and clang 21 in both languages (syntax only).
- A one-parameter predicate body with a quantifier under `||` (my probe had two parameters and was refused for that).
- The C++ matrix was run on the encoder only, not through Silicon.
