# Advisor report 1 (M5b session 1): the checkpoint before lanes Q and R are assembled (2026-12-23, 04:55Z)

**Proceed after the changes.** Six questions settled (Q1, Q2, Q3, Q3b, Q3c, Q4); one is the owner's (Q5 = 1010), and it should go to him now, not at the close. Nothing found through which the assembled fork tip adds a way for a wrong program to verify. Three things need a probe on the pin's build before they are called closed (findings 2, 3 and Q5); finding 2 arrived after the brief and may become a second owner question.

## Questions

**Q1. The leading-attribute fix `19d5ffbaba`.**
- Soundness: the fix fails closed (later declarators get more attributes, never fewer; cerastes then refuses the leading contract, `annotation_checks.cpp` 1250-1253). What it fixes is unsound on `main` today: `lead-hole/hole.c.vpr` has no `requires 0 > 0` on `f_bb__1` and no `assert` in the caller; the twin has both.
- Ruling: settled. (a): it lands with the series, as deviation 1.
- Why: plan §3 T-Q row 14 names this path; handoff §4 makes every fork rule M5b's; Audit Q read it (lost, given twice, misplaced: not found; fails on its parent). The Q re-read compared every declarator's list on the parent and the tip after `f663999699`: identical. Tests: additions only; `il_def.h` untouched.
- Alternative: (b) a later session: the hole outlives one more tip, nothing gained.
- Agrees: yes.

**Q2. T-Q's defaults.**
- Soundness: all three fail closed.
- Ruling: settled. Accept the table, with one correction of fact: the template-body row belongs to builds that can defer prototype instantiations, not to clang mode as such. In cerastes's configuration expect the error for cases 12 and 19.
- Why: `host_envir.h` 787-797, `cmd_line.c` 5854-5866, `cmake/EdgFrontEnd.cmake` 50-56 (cerastes: `DO_IL_LOWERING=0`, `ALL_TEMPLATE_INFO_IN_IL=1`, so no deferral is compiled in); Audit M2 item 1 and the Q re-read finding 1 ran it with `--no_defer_parse_function_templates`: both cases are the Q error. Either reading fails closed (Q re-read, question 4). The consumer needs only "no constant evaluation before the mark" (`register_attributes.cpp` 62-67).
- Alternative: a text-order rule in every mode: it must search unscanned token caches; not small; no soundness gain.
- Agrees: yes, with the correction. Record draft 2 has it; `internal/notes/m5b.md` "Owed by the pin move" item 6, T-Q's "Template bodies", `ext_intf.rst` 5238-5250 and `gh-first-declaration.txt` 32-34 do not (the last two also say a variadic template is scanned at its definition, which the re-read found false on stock).

**Q3. R2's refusals.**
- Soundness: fails closed (refusals only).
- Ruling: settled. Inside R2 as Audit R revised it (plan §2: "revised only by the tables below and the audits"; "in doubt, the error").
- Why: Audit R items 1 and 2 prescribe both; lane R's test changes are additions plus the `_cp` `changes.log`; no `error_msg.txt` change. The R re-read: 49 shapes of `15bc3c9493` and 22 of `a33326287d` refused, non-templates and members of class templates left alone, nothing changed outside registered attributes.
- Alternative: a right evaluation in the rescan: upstream's design, Part U's draft.
- Agrees: yes, after finding 1.

**Q3b. A list or closure.**
- Soundness: (i) fails closed today only because cerastes verifies no template (`encode.cpp` 11561, 12889, 43425). It is not closure: the re-read found one more hole within 20 declaration forms (finding 1).
- Ruling: settled. (i), with a named precondition written into `internal/notes/m5b.md` and record draft 3: the session that first verifies a template's contract (M5) accepts a lambda there only after the rescan's scope is fixed (iii), or after each accepted form is compared with the non-template tree; until then cerastes refuses it.
- Why: (ii) changes accepted fork tests, which plan §3 forbids for `GH-postfunc-lambda-t` and §8 gives to the owner (default: unchanged). The multi-statement bodies are `-subst-error-lambda-ok` cases 3 and 7 and `lambda-t` case 27; the brief's "cases 4 to 6" are single returns. Inside `{ return e; }` the re-read compared 131 template and non-template pairs: 122 equal, none wrong.
- Alternative: (ii) closes statements in the fork for three recordings and an owner question; (iii) is session 2 at the earliest.
- Agrees: yes, with the precondition. Draft 3's "that check is the positive identification" should say what it covers: statements by count (`expr_tree.cpp` 258-268), and inside `e` the expression walker's own list.

**Q3c. The contract not converted to `bool`.**
- Soundness: unsound for a reader that takes the value unconverted; not reachable today (no template is verified).
- Ruling: settled. Both: (i) a small fork commit in session 2 (a failed conversion is the substitution error; must-fail and `-ok` tests), listed in the status entry as an addition and named in 1011's text; (ii) "a contract whose type is not `bool` is refused", owed by M5 whatever the fork does.
- Why: plan §8 (a should-fix item's home); both fail closed today.
- Alternative: (ii) alone leaves an interface that says `(Xb)` and delivers a `double`.
- Agrees: yes. But (ii) goes into `internal/notes/m5b.md`, not `internal/notes/m5.md`: question 1005 forbids editing that file in sessions 1 to 3.

**Q4. Should-fix items not taken.**
- Soundness: fails closed (`spec_marker_on_special_member`, `annotation_checks.cpp` 3324-3345; class instances refused; cerastes lowers nothing and runs in clang mode, where the Q re-read's item 2 is one routine and refused).
- Ruling: settled. Not fixed now. Item 3 keeps its home. Item 1's home changes to a fork commit in session 2, beside Q3c's. The `--g++` limit keeps its home and gains one sentence in `ext_intf.rst`.
- Why: "the upstream draft's to-do" names no session, and the fork's own text says the override is checked (`attribute-registration.md` 483-484); question 1000 makes fork rules M5b's. `ext_intf.rst` says "on any of its declarations", which the Q re-read item 2 shows false in GNU and Microsoft modes.
- Alternative: now: one more code commit and scoped re-read in this assembly, with no consumer before M5.
- Agrees: yes on "not now", no on item 1's home.

**Q5. `main` until the pin moves (1010).**
- Soundness: unsound on `main` today; the brief's default is not fail closed.
- Ruling: the owner's (a soundness finding with no fail-closed fix this session may build: the standing rule in `internal/questions.md`; 1004 allows no cerastes code here). Send it now (push, text, timer): two options need S16 or M4.7, which are live now.
- A third option the brief lacks, (c), fail closed and small: cerastes refuses a function declared by a declarator after the first of its declaration. The IL at today's pin has the flag (`is_decl_after_first_in_comma_list`, `il_def.h` 2252 and 3476 at `f6ef17b29e`; set in `decls.c` 22272-22300); `bb` is always such a declarator; cerastes reads the flag nowhere today. It refuses the shape, not the lost attribute.
- Recommended default to put to him: (c), in a cerastes session he names (S16, M4.7 or a short one on `main`), kept or lifted at the pin move, after Needs 1. With no answer, (a) is all this session can do: handoff §5 says "unsound", with the shape.
- Why not the account: cerastes reads none (no reader in `src/`), and the fork counts the attribute as accounted where it unlinks it (`attribute.c` 4790-4806 at the pin). Why not the unlinked entry: it is not freed, but the IL walk does not deliver it (`tests/annotations/contracts/member_outofclass.cpp.golden` has nothing for the reconciled contract of L14).
- Agrees: partly. The brief missed (c) and the timing.

## Checkpoint findings

1. **Blocking for lane R's picks; lane Q may be picked.** Q re-read (04:40Z): no blocking item. R re-read (04:45Z) item 1: `enum E5 : int;` (also `enum class E6;`, `enum class E7 : T;`) in a rescanned lambda is not refused, and the instance's copy keeps a template-dependent constant; `a33326287d`'s own texts say "declared". Fails closed in cerastes today. Fix in the lane before the picks: the same call at the opaque declaration, cases th07 to th09, the two texts. This is R's third round: whatever is open after it is pinned (plan §3).
2. **Needs a probe now (R re-read item 2; not R's diff, also on `c7c4769bca` and the merge).** `template<class U> concept KL = requires(U a) { requires [] { return sizeof(decltype(a)) > 0; }(); };` folds `KL<int>` to false where g++ and clang say true, with no diagnostic, in a non-template and without any attribute. cerastes takes folded values (record 0024) and treats a concept-id as the front end's (`encode.cpp` 16071-16074). By reading only, the concept's lambda is a routine the encoder refuses (11561). Run Needs 2. If one form verifies: unsound on `main`, to the owner at once, default a cerastes refusal of a concept-id outside a skipped `static_assert`. If all are refused: name the refusal, the pin move adds the forms as tests, the reproducer goes to Part U, and the tip is pin-eligible on that named refusal (plan §8's stop rule).
3. **Should fix: M1 item 2 was closed on four forms.** `m1-item2/` holds inputs only, and all four put the statement expression directly in a function's block. Not tried: an array bound of a local class's member, an enumerator, a `case` label, a bit-field width, a template argument, a default member initializer. If a folded block is not reachable from the IL, the sweep sees nothing, as with the reconciled attribute. Run Needs 3; one that verifies goes to the owner at once. Home: the interpreter refusal as a fork commit in session 2, not only the upstream to-do.
4. **Should fix, before Run T.** The Q re-read's finding 1: reword the template-body paragraph and add the must-fail twin of cases 12 and 19 with `--c++20 --clang_version=210108 --no_defer_parse_function_templates`. After Run T it costs a second Run T. At the assembled tip, run both lanes' `fn` and `fp` cases once with clang mode and deferral off forced (M2's `fnclang2.py`, `fpclang.py`).
5. **Should fix.** `37a500b974` has no test that fails on its parent; report 3 says fold it into `5a68cb29c4`, the brief still counts six. Fold at the pick or log the exception. `f663999699` has no committed test (the Q re-read, note 3, explains why none is possible for F6); `aac8da5bc5`, `190caa2499`, `37694e3910` are tests or notes only. List them in the status entry against plan §2.
6. **Note: the order.** Plan §3 step 4 says R then Q; the brief says Q then R. Q first is right now (its audit passed, it carries Q1's fix, R has a fix to make): log it as deviation 3. Both lanes change `attribute.c`, `class_decl.c` and `ext_intf.rst`, and each trial was on the merge alone: R's picks on top of Q are a combination nobody has built.
7. **Note: assembling before Run M.** No soundness reason against. Conditions: `cerastes` does not move before Run M, Run T and any fix-up's read; Run M runs exactly `81af5f444b`. A fix-up Run M asks for would sit above the lanes: assemble on a trial branch and fast-forward `cerastes-m5b` after Run M, or accept that "the merge lands alone" would lack it.
8. **Note: homes owed in the notes.** M2 item 2 (a copy through a constructor template folded as trivial: Part U candidate, "before M5 or M7 accept such classes"), item 3, item 5 (F-A's must-fail list gains "annotation, pragma, loop"); Audit Q F3 (M8's list of EDG differences); the Q re-read's notes 4 and 7.
9. **Note: F-A and F-D are not closed too early.** I diffed `pragma.c` from the pin to the merge: only `pk_gcc_next_statement` (unroll, ivdep, novector) and `gcc_pk_diagnostic` are new, so T-U's pragma list is complete. F-D wants one line in handoff §5. Run T's acceptance should count the GH cases that ran (Audit Q F8).

## Checked
Read: the brief, plan §§1 to 3, 5, 8, 9, the state log, the four audit reports and both re-reads, both tables, lane reports 3, record drafts 1 to 3, the notes' three sections, `lead-hole/`, the diffs of `19d5ffbaba` and `f663999699`, the lanes' file lists, trailers (none), ancestry of both pins in `81af5f444b`, the cerastes and fork lines cited above.
Taken from the brief or the state log, not verified: every run result (hole.c on S16's build, the four M1 forms, F-D's 14 forms, the two-statement body), the lanes' trial cherry-picks, that m4.7's pin has the same hole (only `main`'s pin was read).

## Needs (each on the pin's build, read only, as the state log's earlier probes)
1. For (c): `scripts/cerastes-fe.sh --c23 --il_display lead-hole/hole.c`: is the flag TRUE on `bb`, also in the block-scope form; and a count of tests that declare a function in a later declarator (its flips).
2. Finding 2: `KL` in the verified file and in an included non-system header, used as `[[cerastes::requires(KL<int>)]]` on a non-template, as `return KL<int> ? 1 : 0;` under `ensures(r, r == 0)`, and as `enum { k = KL<int> };`: each must be rejected or fail.
3. Finding 3's six forms, with the outputs of all ten saved under `m1-item2/`.
4. `--cerastes_walk` of a non-template contract lambda `[]{ struct L { bool b = true; }; return L().b; }()`, and with a `static_assert`: `body return` or `<2 statements>` (for draft 3's sentence).
5. At Part E: cases 12 and 19 and `audit-q-probes/z20` through `cerastes-fe.sh`.
